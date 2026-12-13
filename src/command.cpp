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
    }
    
    if (!lsSkipSpace(ls) && !lsExpectEnd(ls)) {
        std::cout << "Error: Expected a space after the row number." << '\n';
        return false;
    }
    
    switch (lsScanInt(ls, pos.col)) {
    case ERR_LS_NOT_A_NUM:
        std::cout << "Error: Expected a column number." << std::endl;
        return false;
    case ERR_LS_NUM_TOO_LARGE:
        std::cout << "Error: The row number is too large." << std::endl;
        return false;
    }

    // make it 0-indexed
    pos = vecSub(pos, {1, 1});
    return true;
}

bool cmdGameFlagTile(LineStream& ls, Game& game) {
    if (!lsSkip(ls, "f")) {
        return false;
    }
    if (!lsSkipSpace(ls) && !lsExpectEnd(ls)) {
        return false;
    }

    Vector pos;
    if (!scanPos(ls, pos)) {
        return true;
    }

    lsSkipSpace(ls);
    if (!lsExpectEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the column number." << std::endl;
        return true;
    }

    switch (gameFlagTile(game, pos)) {
    case ERR_GAME_TILE_OUTSIDE_FIELD:
        std::cout << "Error: The specified tile is outside the field." << std::endl;
        return true;
    case ERR_GAME_FLAGGED_TILE_IS_OPENED:
        std::cout << "Error: Cannot flag an already open tile." << std::endl;
        return true;
    }

    return true;
}
bool cmdGameOpenTile(LineStream& ls, Game& game) {
    if (!lsExpectInt(ls)) {
        return false;
    }

    Vector pos;
    if (!scanPos(ls, pos)) {
        return true;
    }

    lsSkipSpace(ls);
    if (!lsExpectEnd(ls)) {
        std::cout << "Error: Expected the end of the line after the column number." << std::endl;
        return true;
    }

    switch (gameOpenTile(game, pos)) {
    case ERR_GAME_TILE_OUTSIDE_FIELD:
        std::cout << "Error: The specified tile is outside the field." << std::endl;
        return true;
    case ERR_GAME_OPENED_TILE_IS_FLAGGED:
        std::cout << "Error: Cannot open a flagged tile." << std::endl;
        return true;
    case ERR_GAME_OPENED_TILE_IS_OPENED:
        std::cout << "Error: Cannot open an already open tile." << std::endl; // TODO: this should reveal the adjacent tiles
        return true;
    }

    return true;
}

bool cmdGameAny(LineStream& ls, Game& game) {
    if (cmdGameFlagTile(ls, game)) {
        return true;
    }
    if (cmdGameOpenTile(ls, game)) {
        return true;
    }
    if (lsExpectEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
    return true;
}
