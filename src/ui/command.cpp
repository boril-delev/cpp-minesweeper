/**
 *
 * Solution to course project # 4
 * Introduction to programming course
 * Faculty of Mathematics and Informatics of Sofia University
 * Winter semester 2026/2027
 *
 * @author Boril Delev
 * @idnumber 5MI0600694
 * @compiler GCC
 *
 * Implements a function for every command and a function for printing every command's description
 * as it appears in the help menu.
 *
 */

#include "ui/command.h"
#include "lib/error.h"
#include "ui/line-stream.h"

#include <ctime>
#include <iostream>

struct IntForScanning {
    const char* indefiniteArticle;
    const char* name;
    int* val;
};
bool scanMultipleNums(LineStream& ls, int cnt, IntForScanning nums[]) {
    for (int i = 0; i < cnt; i++) {
        if (i != 0) {
            lsSkipSpace(ls);
        }
        switch (lsScanInt(ls, *nums[i].val)) {
        case ERR_LS_NOT_A_NUM:
            std::cout << "Error: Expected " << nums[i].indefiniteArticle << " " << nums[i].name
                      << "." << std::endl;
            return false;
        case ERR_LS_NUM_TOO_LARGE:
            std::cout << "Error: The " << nums[i].name << " is too large." << std::endl;
            return false;
        case ERR_LS_TRAIL_AFTER_NUM:
            std::cout << "Error: Trailing characters after the " << nums[i].name << "."
                      << std::endl;
            return false;
        }
    }
    return true;
}
bool scanPos(LineStream& ls, Vector& pos) {
    pos = {0, 0};
    IntForScanning nums[] = {
        {"a", "row number", &pos.row},
        {"a", "column number", &pos.col},
    };
    bool result = scanMultipleNums(ls, sizeof(nums) / sizeof(nums[0]), nums);
    pos = vecSub(pos, {1, 1});
    return result;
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

// Returns true if it succeeds.
bool cmdNewGameScanData(LineStream& ls, bool& chosePreset, FieldSettings& fsettings,
                        unsigned long long& seed) {
    chosePreset = false;
    seed = (unsigned long long)std::time(nullptr);
    if (lsSkipWord(ls, "easy")) {
        chosePreset = true;
        fsettings = FIELD_SETTINGS_EASY;
    }
    else if (lsSkipWord(ls, "normal")) {
        chosePreset = true;
        fsettings = FIELD_SETTINGS_NORMAL;
    }
    else if (lsSkipWord(ls, "hard")) {
        chosePreset = true;
        fsettings = FIELD_SETTINGS_HARD;
    }
    else if (lsSkipWord(ls, "expert")) {
        chosePreset = true;
        fsettings = FIELD_SETTINGS_EXPERT;
    }
    else if (lsSkipWord(ls, "custom")) {
        lsSkipSpace(ls);
        IntForScanning nums[] = {
            {"a", "row number", &fsettings.size.row},
            {"a", "column number", &fsettings.size.col},
            {"a", "mine count", &fsettings.bombCnt},
        };
        if (!scanMultipleNums(ls, sizeof(nums) / sizeof(nums[0]), nums)) {
            return false;
        }
    }
    else {
        std::cout << "Error: Expected \"easy\", \"normal\", \"hard\", \"expert\" or \"custom\" "
                     "after \"newgame\"."
                  << std::endl;
        return false;
    }
    return true;
}
// Returns true if it succeeds.
bool cmdNewGameMakeGame(Game& game, FieldSettings fsettings, unsigned long long seed) {
    Game newGame;
    switch (gameNew(newGame, fsettings, seed)) {
    case ERR_GAME_SIZE_TOO_SMALL:
        std::cout << "Error: The field size is too small. The minimum is (" << MIN_FIELD_SIZE.row
                  << ", " << MIN_FIELD_SIZE.col << ")." << std::endl;
        return false;
    case ERR_GAME_SIZE_TOO_LARGE:
        std::cout << "Error: The field size is too large. The maximum is (" << MAX_FIELD_SIZE.row
                  << ", " << MAX_FIELD_SIZE.col << ")." << std::endl;
        return false;
    case ERR_GAME_TOO_FEW_BOMBS:
        std::cout << "Error: There are too few mines. The minimum is " << MIN_BOMB_PERCENT
                  << "% (which is " << getMinBombCnt(fsettings.size) << " for this field size)."
                  << std::endl;
        return false;
    case ERR_GAME_TOO_MANY_BOMBS:
        std::cout << "Error: There are too many mines. The maximum is " << MAX_BOMB_PERCENT
                  << "% (which is " << getMaxBombCnt(fsettings.size) << " for this field size)."
                  << std::endl;
        return false;
    }
    gameDel(game);
    game = newGame;
    return true;
}
int cmdNewGame(LineStream& ls, Game& game) {
    if (!lsSkipWord(ls, "newgame")) {
        return CMD_STATUS_WRONG_CMD;
    }
    lsSkipSpace(ls);

    bool chosePreset;
    FieldSettings fsettings;
    unsigned long long seed;
    if (!cmdNewGameScanData(ls, chosePreset, fsettings, seed)) {
        return CMD_STATUS_FAIL;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the "
                  << (chosePreset ? "game type" : "mine count") << "." << std::endl;
        return CMD_STATUS_FAIL;
    }

    return cmdNewGameMakeGame(game, fsettings, seed) ? CMD_STATUS_SUCCESS : CMD_STATUS_FAIL;
}
int cmdRestartGame(LineStream& ls, Game& game) {
    int status = oneWordCmd(ls, "restart");
    if (status == CMD_STATUS_SUCCESS) {
        gameDel(game);
        gameNew(game, game.fsettings, game.seed);
    }
    return status;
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
void cmdPrintHelpForNewGameCustom() {
    cmdPrintHelpLine("> newgame custom <rows> <columns> <mine count>");
    cmdPrintHelpLine("Starts a new game with the selected properties.");
    cmdPrintHelpLine("- Replace <rows> with the number of rows on the field.");
    cmdPrintHelpLine("- Replace <columns> with the number of columns on the field.");
    cmdPrintHelpLine("- Replace <mine count> with the number of mines on the field.");
}
void cmdPrintHelpForRestartGame() {
    cmdPrintHelpLine("> restart");
    cmdPrintHelpLine("Restarts the game with the same mine field.");
    cmdPrintHelpLine(
        "Please note that there might be a slight variation in the mine placement based");
    cmdPrintHelpLine("on the initial tile you choose to open (since it never contains a mine).");
}

void cmdPrintHelpForOpenTile() {
    cmdPrintHelpLine("> <row> <column>");
    cmdPrintHelpLine("Opens the tile at the specified position.");
    cmdPrintHelpLine(
        "Replace <row> and <column> with the row and column of the tile you wish to open.");
    cmdPrintHelpLine(
        "If the tile is already open and its number equals the number of flags around it,");
    cmdPrintHelpLine("then its adjacent tiles are open.");
}
void cmdPrintHelpForFlagTile() {
    cmdPrintHelpLine("> f <row> <column>");
    cmdPrintHelpLine("Flags the tile at the specified position.");
    cmdPrintHelpLine(
        "Replace <row> and <column> with the row and column of the tile you wish to flag.");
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
