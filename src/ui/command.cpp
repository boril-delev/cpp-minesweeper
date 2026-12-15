#include "ui/command.h"
#include "lib/error.h"

#include <iostream>
#include <random>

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
int cmdClear(LineStream& ls) {
    return oneWordCmd(ls, "clear");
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
        fsettings = FIELD_SETTINGS_EXPERT;
        validOption = true;
    }

    if (!validOption) {
        std::cout << "Error: Expected \"easy\", \"normal\", \"hard\" or \"expert\" after \"newgame\"." << std::endl;
        return CMD_STATUS_FAIL;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the game type." << std::endl;
        return CMD_STATUS_FAIL;
    }
    seed = std::random_device()();
    return CMD_STATUS_SUCCESS;
}
int cmdRestartGame(LineStream& ls) {
    return oneWordCmd(ls, "restart");
}

int cmdOpenTile(LineStream& ls, Game& game) {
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
int cmdFlagTile(LineStream& ls, Game& game) {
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
    cmdPrintHelpLine("> help");
    cmdPrintHelpLine("Shows this help page.");
}
void cmdPrintHelpForQuit() {
    cmdPrintHelpLine("> quit");
    cmdPrintHelpLine("Quits the program.");
}
void cmdPrintHelpForClear() {
    cmdPrintHelpLine("> clear");
    cmdPrintHelpLine("Clears the screen.");
}
void cmdPrintHelpForMenu() {
    cmdPrintHelpLine("> menu");
    cmdPrintHelpLine("Return to the menu.");
}

void cmdPrintHelpForNewGame() {
    cmdPrintHelpLine("> newgame <difficulty>");
    cmdPrintHelpLine("Starts a new game with the selected difficulty.");
    cmdPrintHelpLine("Replace <difficulty> with one of:");
    cmdPrintHelpLine("- easy");
    cmdPrintHelpLine("- normal");
    cmdPrintHelpLine("- hard");
    cmdPrintHelpLine("- expert");
}
void cmdPrintHelpForRestartGame() {
    cmdPrintHelpLine("> restart");
    cmdPrintHelpLine("Restarts the game with the same mine field.");
    cmdPrintHelpLine("Please note that there might be a slight variation in the mine placement based");
    cmdPrintHelpLine("on the initial tile you choose to open (since it never contains a mine).");
}

void cmdPrintHelpForOpenTile() {
    cmdPrintHelpLine("> <row> <column>");
    cmdPrintHelpLine("Opens the tile at the specified position.");
    cmdPrintHelpLine("Replace <row> and <column> with the row and column of the tile you wish to open.");
    cmdPrintHelpLine("If the tile is already open and its number equals the number of flags around it,");
    cmdPrintHelpLine("then its adjacent tiles are open.");
}
void cmdPrintHelpForFlagTile() {
    cmdPrintHelpLine("> f <row> <column>");
    cmdPrintHelpLine("Flags the tile at the specified position.");
    cmdPrintHelpLine("Replace <row> and <column> with the row and column of the tile you wish to flag.");
    cmdPrintHelpLine("If the tile is already flagged, it gets unflagged.");
}
void cmdPrintHelpForGameHint() {
    cmdPrintHelpLine("> hint");
    cmdPrintHelpLine("For each open tile on the field it does the following:");
    cmdPrintHelpLine("- Opens its closed adjacent tiles if the tile's number equals the number of");
    cmdPrintHelpLine("  flags around it.");
    cmdPrintHelpLine("- Flags its closed adjacent tiles if the tile's number equals the number of");
    cmdPrintHelpLine("  closed or flagged tiles around it.");
}
