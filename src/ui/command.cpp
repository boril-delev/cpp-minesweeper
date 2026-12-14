#include "ui/command.h"
#include "lib/error.h"

#include <iostream>
#include <chrono>

bool scanPos(LineStream& ls, Vector& pos) {
    switch (lsScanInt(ls, pos.row)) {
    case ERR_LS_NOT_A_NUM:
        std::cout << "Error: Expected a row number." << std::endl;
        return false;
    case ERR_LS_NUM_TOO_LARGE:
        std::cout << "Error: The row number is too large." << std::endl;
        return false;
    case ERR_LS_TRAIL_AFTER_NUM:
        std::cout << "Error: Trailing characters after the row number." << std::endl;
        return false;
    }
    lsSkipSpace(ls);
    
    switch (lsScanInt(ls, pos.col)) {
    case ERR_LS_NOT_A_NUM:
        std::cout << "Error: Expected a column number." << std::endl;
        return false;
    case ERR_LS_NUM_TOO_LARGE:
        std::cout << "Error: The column number is too large." << std::endl;
        return false;
    case ERR_LS_TRAIL_AFTER_NUM:
        std::cout << "Error: Trailing characters after the column number." << std::endl;
        return false;
    }

    // make it 0-indexed
    pos = vecSub(pos, {1, 1});
    return true;
}

int oneWordCmd(LineStream& ls, const char* word) {
    if (!lsSkipWord(ls, word)) {
        return CMD_STATUS_WRONG_CMD;
    }
    lsSkipSpace(ls);
    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after \"" << word << "\"." << std::endl;
        return CMD_STATUS_FAIL;
    }
    return CMD_STATUS_SUCCESS;
}

int cmdHelp(LineStream& ls) {
    return oneWordCmd(ls, "help");
}
int cmdQuit(LineStream& ls) {
    return oneWordCmd(ls, "quit");
}
int cmdMenu(LineStream& ls) {
    return oneWordCmd(ls, "menu");
}

int cmdNewGame(LineStream& ls, FieldSettings& fsettings, unsigned long long& seed) {
    if (!lsSkipWord(ls, "newgame")) {
        return CMD_STATUS_WRONG_CMD;
    }
    lsSkipSpace(ls);

    bool validOption = false;
    if (lsSkipWord(ls, "easy")) {
        fsettings = FIELD_SETTINGS_EASY;
        validOption = true;
    }
    if (lsSkipWord(ls, "normal")) {
        fsettings = FIELD_SETTINGS_NORMAL;
        validOption = true;
    }
    if (lsSkipWord(ls, "hard")) {
        fsettings = FIELD_SETTINGS_HARD;
        validOption = true;
    }
    if (lsSkipWord(ls, "expert")) {
        fsettings = FIELD_SETTINGS_HARD;
        validOption = true;
    }
    
    if (!validOption) {
        std::cout << "Expected \"easy\", \"normal\", \"hard\" or \"expert\" after \"newgame\"." << std::endl;
        return CMD_STATUS_FAIL;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the game type." << std::endl;
        return CMD_STATUS_FAIL;
    }
    seed = std::chrono::steady_clock::now().time_since_epoch().count();
    return CMD_STATUS_SUCCESS;
}

int cmdGameRestart(LineStream& ls, Game& game, FieldSettings fsettings, unsigned long long seed) {
    int status = oneWordCmd(ls, "restart");
    if (status == CMD_STATUS_SUCCESS) {
        gameDel(game);
        gameNew(game, fsettings, seed);
    }
    return status;
}
int cmdGameOpenTile(LineStream& ls, Game& game) {
    if (!lsIsAtInt(ls)) {
        return CMD_STATUS_WRONG_CMD;
    }

    Vector pos;
    if (!scanPos(ls, pos)) {
        return CMD_STATUS_FAIL;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the column number." << std::endl;
        return CMD_STATUS_FAIL;
    }

    switch (gameOpenTile(game, pos)) {
    case ERR_GAME_TILE_OUTSIDE_FIELD:
        std::cout << "Error: The specified tile is outside the field." << std::endl;
        return CMD_STATUS_FAIL;
    case ERR_GAME_OPEN_TILE_IS_FLAGGED:
        std::cout << "Error: Cannot open a flagged tile." << std::endl;
        return CMD_STATUS_FAIL;
    }

    return CMD_STATUS_SUCCESS;
}
int cmdGameFlagTile(LineStream& ls, Game& game) {
    if (!lsSkipWord(ls, "f")) {
        return CMD_STATUS_WRONG_CMD;
    }
    lsSkipSpace(ls);
    
    Vector pos;
    if (!scanPos(ls, pos)) {
        return CMD_STATUS_FAIL;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the column number." << std::endl;
        return CMD_STATUS_FAIL;
    }

    switch (gameFlagTile(game, pos)) {
    case ERR_GAME_TILE_OUTSIDE_FIELD:
        std::cout << "Error: The specified tile is outside the field." << std::endl;
        return CMD_STATUS_FAIL;
    case ERR_GAME_FLAGGED_TILE_IS_OPEN:
        std::cout << "Error: Cannot flag an already open tile." << std::endl;
        return CMD_STATUS_FAIL;
    }

    return CMD_STATUS_SUCCESS;
}
int cmdGameHint(LineStream& ls, Game& game) {
    int status = oneWordCmd(ls, "hint");
    if (status == CMD_STATUS_SUCCESS) {
        gameHint(game);
    }
    return status;
}

void cmdPrintHelpLine(const char* message) {
    std::cout << HELP_PREFIX << message << std::endl;
}

void cmdPrintHelpForHelp() {
    std::cout << HELP_PREFIX << "> help" << std::endl;
    std::cout << HELP_PREFIX << "Shows this help page." << std::endl;
}
void cmdPrintHelpForQuit() {
    std::cout << HELP_PREFIX << "> quit" << std::endl;
    std::cout << HELP_PREFIX << "Quits the program." << std::endl;
}
void cmdPrintHelpForMenu() {
    std::cout << HELP_PREFIX << "> menu" << std::endl;
    std::cout << HELP_PREFIX << "Return to the menu." << std::endl;
}

void cmdPrintHelpForNewGame() {
    std::cout << HELP_PREFIX << "> newgame <difficulty>" << std::endl;
    std::cout << HELP_PREFIX << "Starts a new game with the selected difficulty." << std::endl;
    std::cout << HELP_PREFIX << "Replace <difficulty> with one of:" << std::endl;
    std::cout << HELP_PREFIX << "- easy" << std::endl;
    std::cout << HELP_PREFIX << "- normal" << std::endl;
    std::cout << HELP_PREFIX << "- hard" << std::endl;
    std::cout << HELP_PREFIX << "- expert" << std::endl;
}

void cmdPrintHelpForGameRestart() {
    std::cout << HELP_PREFIX << "> restart" << std::endl;
    std::cout << HELP_PREFIX << "Restarts the game with the same mine field." << std::endl;
    std::cout << HELP_PREFIX << "Please note that there might be a slight variation in the mine placement based" << std::endl;
    std::cout << HELP_PREFIX << "on the initial tile you choose to open (since it never contains a mine)." << std::endl;
}
void cmdPrintHelpForGameOpenTile() {
    std::cout << HELP_PREFIX << "> <row> <column>" << std::endl;
    std::cout << HELP_PREFIX << "Opens the tile at the specified position." << std::endl;
    std::cout << HELP_PREFIX << "Replace <row> and <column> with the row and column of the tile you wish to open." << std::endl;
    std::cout << HELP_PREFIX << "If the tile is already open and its number equals the number of flags around it," << std::endl;
    std::cout << HELP_PREFIX << "then its adjacent tiles are open." << std::endl;
}
void cmdPrintHelpForGameFlagTile() {
    std::cout << HELP_PREFIX << "> f <row> <column>" << std::endl;
    std::cout << HELP_PREFIX << "Flags the tile at the specified position." << std::endl;
    std::cout << HELP_PREFIX << "Replace <row> and <column> with the row and column of the tile you wish to open." << std::endl;
    std::cout << HELP_PREFIX << "If the tile is already flagged, it gets unflagged." << std::endl;
}
void cmdPrintHelpForGameHint() {
    std::cout << HELP_PREFIX << "> hint" << std::endl;
    std::cout << HELP_PREFIX << "For each open tile on the field it does the following:" << std::endl;
    std::cout << HELP_PREFIX << "- Opens its closed adjacent tiles if the tile's number equals the number of" << std::endl;
    std::cout << HELP_PREFIX << "  flags around it." << std::endl;
    std::cout << HELP_PREFIX << "- Flags its closed adjacent tiles if the tile's number equals the number of" << std::endl;
    std::cout << HELP_PREFIX << "  closed or flagged tiles around it." << std::endl;
}
