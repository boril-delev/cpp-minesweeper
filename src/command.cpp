#include "command.h"
#include "error.h"

#include <iostream>
#include <chrono>

// Returns `false` if it fails.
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

int cmdMenuNewGame(LineStream& ls, FieldSettings& fsettings, unsigned long long& seed) {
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
int cmdMenuQuit(LineStream& ls) {
    return oneWordCmd(ls, "quit");
}

int cmdGameHint(LineStream& ls, Game& game) {
    int status = oneWordCmd(ls, "hint");
    if (status == CMD_STATUS_SUCCESS) {
        gameHint(game);
    }
    return status;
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

int cmdGameRestart(LineStream& ls, Game& game, FieldSettings fsettings, unsigned long long seed) {
    int status = oneWordCmd(ls, "restart");
    if (status == CMD_STATUS_SUCCESS) {
        gameDel(game);
        gameNew(game, fsettings, seed);
    }
    return status;
}
int cmdGameMenu(LineStream& ls) {
    return oneWordCmd(ls, "menu");
}
int cmdGameQuit(LineStream& ls) {
    return oneWordCmd(ls, "quit");
}
