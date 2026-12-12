#include "game.h"
#include "error.h"

#include <iostream>

int gameStateNew(Game& game, const FieldSettings settings) {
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
    pfieldNew(game.pfield, settings.size);
}
void gameStateDel(Game& game) {
    pfieldDel(game.pfield);
    if (fieldIsInitialized(game.field)) {
        fieldDel(game.field);
    }
}

void print(const Game& game, const PlayerSettings& psettings) {
    for (int row = 0; row < game.settings.size.row; row++) {
        for (int col = 0; col < game.settings.size.col; col++) {
            char symbol = pfieldGet(game.pfield, {row, col});
            switch (symbol) {
            case '.':
                std::cout << psettings.unopenedSymbol;
                break;
            case 'F':
                std::cout << psettings.flaggedSymbol;
                break;
            case '0':
                std::cout << psettings.opened0Symbol;
                break;
            case '#':
                std::cout << psettings.openedBombSymbol;
                break;
            default:
                std::cout << symbol;
                break;
            }
            std::cout << " ";
        }
        std::cout << std::endl;
    }
}

int gameOpenTile(Game& game, Vector pos) {
    if (!vecIsInBounds(game.settings.size, pos)) {
        return ERR_GAME_TILE_OUTSIDE_FIELD;
    }
    char symbol = pfieldGet(game.pfield, pos);
    if (symbol == 'F') {
        return ERR_GAME_OPENED_TILE_IS_FLAGGED;
    }
    if (symbol != '.') {
        return ERR_GAME_OPENED_TILE_IS_OPENED;
    }
    if (!fieldIsInitialized(game.field)) {
        fieldNew(game.field, game.settings, pos);
    }
    char newSymbol = fieldGetSymbol(game.field, pos);
    pfieldSet(game.pfield, pos, newSymbol);
}
int gameFlagTile(Game& game, Vector pos) {
    if (!vecIsInBounds(game.settings.size, pos)) {
        return ERR_GAME_TILE_OUTSIDE_FIELD;
    }
    if (pfieldGet(game.pfield, pos) != '.') {
        return ERR_GAME_FLAGGED_TILE_IS_OPENED;
    }
}
