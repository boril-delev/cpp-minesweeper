#include "game.h"
#include "error.h"

#include <iostream>

int gameNew(Game& game, const FieldSettings settings, unsigned long long seed) {
    if (settings.size.row < MIN_FIELD_SIZE.row || settings.size.col < MIN_FIELD_SIZE.col) {
        return ERR_GAME_SIZE_TOO_SMALL;
    }
    if (settings.size.row > MAX_FIELD_SIZE.row || settings.size.col > MAX_FIELD_SIZE.col) {
        return ERR_GAME_SIZE_TOO_LARGE;
    }
    int tileCnt = settings.size.row * settings.size.col;
    if (settings.bombCnt < tileCnt * MIN_BOMBS_PERCENT / 100 || settings.bombCnt < MIN_BOMBS_CNT) {
        return ERR_GAME_TOO_FEW_BOMBS;
    }
    if (settings.bombCnt > tileCnt * MAX_BOMBS_PERCENT / 100) {
        return ERR_GAME_TOO_MANY_BOMBS;
    }
    game.settings = settings;
    game.seed = seed;
    pfieldNew(game.pfield, settings.size);
    return ERR_NONE;
}
void gameDel(Game& game) {
    pfieldDel(game.pfield);
    if (fieldIsInitialized(game.field)) {
        fieldDel(game.field);
    }
}

bool gameIsWon(const Game& game) {
    if (!fieldIsInitialized(game.field)) {
        return false;
    }
    for (int row = 0; row < game.settings.size.row; row++) {
        for (int col = 0; col < game.settings.size.col; col++) {
            Vector pos = {row, col};
            if (!fieldGet(game.field, pos) && pfieldGet(game.pfield, pos) != 'o') {
                return false;
            }
        }
    }
    return true;
}
bool gameIsLost(const Game& game) {
    if (!fieldIsInitialized(game.field)) {
        return false;
    }
    for (int row = 0; row < game.settings.size.row; row++) {
        for (int col = 0; col < game.settings.size.col; col++) {
            Vector pos = {row, col};
            if (fieldGet(game.field, pos) && pfieldGet(game.pfield, pos) == 'o') {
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
void printWithPadding(char x, int padding) {
    printRepeat(' ', padding - 1);
    std::cout << x;
}
void printWithPadding(int x, int padding) {
    printRepeat(' ', padding - digitsCnt(x));
    std::cout << x;
}
void gamePrint(const Game& game, const PlayerSettings& psettings) {
    Vector sizeDigitsCnt = {digitsCnt(game.settings.size)};
    printRepeat(' ', sizeDigitsCnt.row + 1);
    std::cout << "|";
    for (int col = 0; col < game.settings.size.col; col++) {
        std::cout << " ";
        printWithPadding(col + 1, sizeDigitsCnt.col);
    }
    std::cout << std::endl;
    printRepeat('-', sizeDigitsCnt.row + 1);
    std::cout << "+";
    for (int col = 0; col < game.settings.size.col; col++) {
        printRepeat('-', sizeDigitsCnt.col);
        std::cout << "-";
    }
    std::cout << std::endl;
    for (int row = 0; row < game.settings.size.row; row++) {
        printWithPadding(row + 1, sizeDigitsCnt.row + 1);
        std::cout << "|";
        for (int col = 0; col < game.settings.size.col; col++) {
            Vector pos = {row, col};
            char symbol = pfieldGet(game.pfield, pos);
            char displaySymbol = symbol;
            switch (symbol) {
            case 'c':
                displaySymbol = psettings.closedSymbol;
                break;
            case 'f':
                displaySymbol = psettings.flaggedSymbol;
                break;
            case 'o':
                bool isBomb = fieldGet(game.field, pos);
                int adjBombCnt = fieldGetAdjCnt(game.field, pos, true);
                displaySymbol = isBomb ? psettings.openBombSymbol : (adjBombCnt == 0 ? psettings.open0Symbol : adjBombCnt + '0');
                break;
            }
            std::cout << " ";
            printWithPadding(displaySymbol, sizeDigitsCnt.col);
        }
        std::cout << std::endl;
    }
}

void gameOpenTiles0(Game& game, Vector pos) {
    pfieldSet(game.pfield, pos, 'o');
    if (fieldGetAdjCnt(game.field, pos, true) != 0) {
        return;
    }
    for (int i = 0; i < ADJ_OFFSET_CNT; i++) {
        Vector adjacentPos = vecAdd(pos, ADJ_OFFSETS[i]);
        if (vecIsInBounds(game.settings.size, adjacentPos) && pfieldGet(game.pfield, adjacentPos) == 'c') {
            gameOpenTiles0(game, adjacentPos);
        }
    }
}
int gameOpenTile(Game& game, Vector pos) {
    if (!vecIsInBounds(game.settings.size, pos)) {
        return ERR_GAME_TILE_OUTSIDE_FIELD;
    }
    char symbol = pfieldGet(game.pfield, pos);
    if (symbol == 'f') {
        return ERR_GAME_OPEN_TILE_IS_FLAGGED;
    }
    if (symbol == 'o') {
        return ERR_GAME_OPEN_TILE_IS_OPEN;
    }
    if (!fieldIsInitialized(game.field)) {
        fieldNew(game.field, game.settings, game.seed, pos);
    }
    gameOpenTiles0(game, pos);
    return ERR_NONE;
}
int gameFlagTile(Game& game, Vector pos) {
    if (!vecIsInBounds(game.settings.size, pos)) {
        return ERR_GAME_TILE_OUTSIDE_FIELD;
    }
    char symbol = pfieldGet(game.pfield, pos);
    if (symbol == 'o') {
        return ERR_GAME_FLAGGED_TILE_IS_OPEN;
    }
    pfieldSet(game.pfield, pos, symbol == 'f' ? 'c' : 'f');
    return ERR_NONE;
}
