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
 * Implements the helper functions for the `Game` struct including the possible actions (opening
 * and flagging a tile and getting a hint) and win/lose conditions.
 *
 */

#include "game/game.h"
#include "lib/error.h"

#include <iostream>

int gameNew(Game& game, FieldSettings fsettings, unsigned long long seed) {
    if (fsettings.size.row < MIN_FIELD_SIZE.row || fsettings.size.col < MIN_FIELD_SIZE.col) {
        return ERR_GAME_SIZE_TOO_SMALL;
    }
    if (fsettings.size.row > MAX_FIELD_SIZE.row || fsettings.size.col > MAX_FIELD_SIZE.col) {
        return ERR_GAME_SIZE_TOO_LARGE;
    }
    if (fsettings.bombCnt < getMinBombCnt(fsettings.size)) {
        return ERR_GAME_TOO_FEW_BOMBS;
    }
    if (fsettings.bombCnt > getMaxBombCnt(fsettings.size)) {
        return ERR_GAME_TOO_MANY_BOMBS;
    }
    game.isInitialized = true;
    game.fsettings = fsettings;
    game.seed = seed;
    pfieldNew(game.pfield, fsettings.size);
    return ERR_NONE;
}
void gameDel(Game& game) {
    if (game.isInitialized) {
        pfieldDel(game.pfield);
        fieldDel(game.field);
        game.isInitialized = false;
    }
}

bool gameIsWon(Game game) {
    if (!game.field.isInitialized) {
        return false;
    }
    for (int row = 0; row < game.fsettings.size.row; row++) {
        for (int col = 0; col < game.fsettings.size.col; col++) {
            if (!game.field.bombs[row][col] && game.pfield.symbols[row][col] != PFIELD_OPEN_TILE) {
                return false;
            }
        }
    }
    return true;
}
bool gameIsLost(Game game) {
    if (!game.field.isInitialized) {
        return false;
    }
    for (int row = 0; row < game.fsettings.size.row; row++) {
        for (int col = 0; col < game.fsettings.size.col; col++) {
            if (game.field.bombs[row][col] && game.pfield.symbols[row][col] == PFIELD_OPEN_TILE) {
                return true;
            }
        }
    }
    return false;
}

int digitsCnt(int x) {
    int digitsCnt = 0;
    do {
        x /= 10;
        digitsCnt++;
    } while (x > 0);
    return digitsCnt;
}
Vector digitsCnt(Vector v) {
    return {digitsCnt(v.row), digitsCnt(v.col)};
}
void printRepeat(char c, int cnt) {
    for (int i = 0; i < cnt; i++) {
        std::cout << c;
    }
}
void printWithPadding(char x, int totalWidth) {
    printRepeat(' ', totalWidth - 1);
    std::cout << x;
}
void printWithPadding(int x, int totalWidth) {
    printRepeat(' ', totalWidth - digitsCnt(x));
    std::cout << x;
}
char symbolAt(Game game, Vector pos, PlayerSettings psettings) {
    char symbol = game.pfield.symbols[pos.row][pos.col];
    switch (symbol) {
    case PFIELD_CLOSED_TILE:
        return psettings.closedSymbol;
        break;
    case PFIELD_FLAGGED_TILE:
        return psettings.flaggedSymbol;
        break;
    case PFIELD_OPEN_TILE:
        bool bomb = game.field.bombs[pos.row][pos.col];
        int adjBombCnt = fieldGetAdjCnt(game.field, pos, true);
        return bomb ? psettings.openBombSymbol : (adjBombCnt == 0 ? psettings.open0Symbol : (char)(adjBombCnt + '0'));
        break;
    }
    return '?'; // unreachable
}
void gamePrint(Game game, PlayerSettings psettings) {
    Vector sizeDigitsCnt = {digitsCnt(game.fsettings.size)};
    std::cout << "Field:" << std::endl;

    // prints the first row
    printRepeat(' ', sizeDigitsCnt.row + 1);
    std::cout << "|";
    for (int col = 0; col < game.fsettings.size.col; col++) {
        std::cout << " ";
        printWithPadding(col + 1, sizeDigitsCnt.col);
    }
    std::cout << std::endl;
    // prints the border below the first row
    printRepeat('-', sizeDigitsCnt.row + 1);
    std::cout << "+";
    for (int col = 0; col < game.fsettings.size.col; col++) {
        printRepeat('-', sizeDigitsCnt.col);
        std::cout << "-";
    }
    std::cout << std::endl;

    // prints the remainder of the table
    for (int row = 0; row < game.fsettings.size.row; row++) {
        printWithPadding(row + 1, sizeDigitsCnt.row + 1);
        std::cout << "|";
        for (int col = 0; col < game.fsettings.size.col; col++) {
            std::cout << " ";
            printWithPadding(symbolAt(game, {row, col}, psettings), sizeDigitsCnt.col);
        }
        std::cout << std::endl;
    }

    int bombCnt = game.fsettings.bombCnt;
    int flaggedCnt = pfieldGetCnt(game.pfield, PFIELD_FLAGGED_TILE);
    std::cout << "Mines remaining: " << bombCnt - flaggedCnt << std::endl;
}

void openAdjTiles(Game& game, Vector pos);
void openTile(Game& game, Vector pos) {
    game.pfield.symbols[pos.row][pos.col] = PFIELD_OPEN_TILE;
    int bombCnt = fieldGetAdjCnt(game.field, pos, true);
    if (bombCnt == 0 && !game.field.bombs[pos.row][pos.col]) {
        openAdjTiles(game, pos);
    }
}
void openAdjTiles(Game& game, Vector pos) {
    for (int i = 0; i < ADJ_TILE_OFFSET_CNT; i++) {
        Vector adjPos = vecAdd(pos, ADJ_TILE_OFFSETS[i]);
        if (!vecIsInBounds(game.fsettings.size, adjPos)) {
            continue;
        }
        if (game.pfield.symbols[adjPos.row][adjPos.col] == PFIELD_CLOSED_TILE) {
            openTile(game, adjPos);
        }
    }
}
int gameOpenTile(Game& game, Vector pos) {
    if (!vecIsInBounds(game.fsettings.size, pos)) {
        return ERR_GAME_TILE_OUTSIDE_FIELD;
    }
    char symbol = game.pfield.symbols[pos.row][pos.col];
    if (symbol == PFIELD_FLAGGED_TILE) {
        return ERR_GAME_OPEN_TILE_IS_FLAGGED;
    }
    if (!game.field.isInitialized) {
        fieldNew(game.field, game.fsettings, game.seed, pos);
    }
    if (symbol == PFIELD_CLOSED_TILE) {
        openTile(game, pos);
    }
    else if (symbol == PFIELD_OPEN_TILE) {
        int bombCnt = fieldGetAdjCnt(game.field, pos, true);
        int flagCnt = pfieldGetAdjCnt(game.pfield, pos, PFIELD_FLAGGED_TILE);
        if (flagCnt == bombCnt) {
            openAdjTiles(game, pos);
        }
    }
    return ERR_NONE;
}

void flagAdjTiles(Game& game, Vector pos) {
    for (int i = 0; i < ADJ_TILE_OFFSET_CNT; i++) {
        Vector adjPos = vecAdd(pos, ADJ_TILE_OFFSETS[i]);
        if (!vecIsInBounds(game.fsettings.size, adjPos)) {
            continue;
        }
        if (game.pfield.symbols[adjPos.row][adjPos.col] == PFIELD_CLOSED_TILE) {
            game.pfield.symbols[adjPos.row][adjPos.col] = PFIELD_FLAGGED_TILE;
        }
    }
}
int gameFlagTile(Game& game, Vector pos) {
    if (!vecIsInBounds(game.fsettings.size, pos)) {
        return ERR_GAME_TILE_OUTSIDE_FIELD;
    }
    char symbol = game.pfield.symbols[pos.row][pos.col];
    if (symbol == PFIELD_OPEN_TILE) {
        return ERR_GAME_FLAGGED_TILE_IS_OPEN;
    }
    game.pfield.symbols[pos.row][pos.col] = (symbol == PFIELD_FLAGGED_TILE ? PFIELD_CLOSED_TILE : PFIELD_FLAGGED_TILE);
    return ERR_NONE;
}

void gameHint(Game& game) {
    PlayerField oldPfield;
    pfieldNewCopy(oldPfield, game.pfield);
    for (int row = 0; row < game.fsettings.size.row; row++) {
        for (int col = 0; col < game.fsettings.size.col; col++) {
            Vector pos = {row, col};
            if (oldPfield.symbols[pos.row][pos.col] != PFIELD_OPEN_TILE) {
                continue;
            }
            int adjBombCnt = fieldGetAdjCnt(game.field, pos, true);
            int adjClosedCnt = pfieldGetAdjCnt(oldPfield, pos, PFIELD_CLOSED_TILE);
            int adjFlaggedCnt = pfieldGetAdjCnt(oldPfield, pos, PFIELD_FLAGGED_TILE);
            if (adjBombCnt == adjFlaggedCnt) {
                openAdjTiles(game, pos);
            }
            if (adjBombCnt == adjClosedCnt + adjFlaggedCnt) {
                flagAdjTiles(game, pos);
            }
        }
    }
    pfieldDel(oldPfield);
}
