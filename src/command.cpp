#include "command.h"
#include "error.h"

#include <iostream>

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

bool cmdGameHint(LineStream& ls, Game& game) {
    if (!lsSkipWord(ls, "hint")) {
        return false;
    }
    lsSkipSpace(ls);
    
    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after \"hint\"." << std::endl;
        return true;
    }
    
    gameHint(game);
    return true;
}
bool cmdGameFlagTile(LineStream& ls, Game& game) {
    if (!lsSkipWord(ls, "f")) {
        return false;
    }
    lsSkipSpace(ls);
    
    Vector pos;
    if (!scanPos(ls, pos)) {
        return true;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the column number." << std::endl;
        return true;
    }

    switch (gameFlagTile(game, pos)) {
    case ERR_GAME_TILE_OUTSIDE_FIELD:
        std::cout << "Error: The specified tile is outside the field." << std::endl;
        return true;
    case ERR_GAME_FLAGGED_TILE_IS_OPEN:
        std::cout << "Error: Cannot flag an already open tile." << std::endl;
        return true;
    }

    return true;
}
bool cmdGameOpenTile(LineStream& ls, Game& game) {
    if (!lsIsAtInt(ls)) {
        return false;
    }

    Vector pos;
    if (!scanPos(ls, pos)) {
        return true;
    }
    lsSkipSpace(ls);

    if (!lsIsAtEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the column number." << std::endl;
        return true;
    }

    switch (gameOpenTile(game, pos)) {
    case ERR_GAME_TILE_OUTSIDE_FIELD:
        std::cout << "Error: The specified tile is outside the field." << std::endl;
        return true;
    case ERR_GAME_OPEN_TILE_IS_FLAGGED:
        std::cout << "Error: Cannot open a flagged tile." << std::endl;
        return true;
    }

    return true;
}

bool cmdGameAny(LineStream& ls, Game& game) {
    lsSkipSpace(ls);
    if (cmdGameHint(ls, game)) {
        return true;
    }
    if (cmdGameFlagTile(ls, game)) {
        return true;
    }
    if (cmdGameOpenTile(ls, game)) {
        return true;
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
    return true;
}
