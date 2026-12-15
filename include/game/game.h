#pragma once

#include "game/field.h"
#include "game/player-field.h"

struct Game {
    bool initialized = false;
    FieldSettings settings;
    unsigned long long seed;
    Field field;
    PlayerField pfield;
};

// Returns `ERR_NONE`, `ERR_GAME_SIZE_TOO_SMALL`, `ERR_GAME_SIZE_TOO_LARGE`, `ERR_GAME_TOO_FEW_BOMBS` or `ERR_GAME_TOO_MANY_BOMBS`.
int gameNew(Game& game, FieldSettings settings, unsigned long long seed);
void gameDel(Game& game);

bool gameIsWon(Game game);
bool gameIsLost(Game game);

void gamePrint(Game game, PlayerSettings psettings);

// Returns `ERR_NONE`, `ERR_GAME_TILE_OUTSIDE_FIELD` or `ERR_GAME_OPEN_TILE_IS_FLAGGED`.
int gameOpenTile(Game& game, Vector pos);
// Returns `ERR_NONE`, `ERR_GAME_TILE_OUTSIDE_FIELD` or `ERR_GAME_FLAGGED_TILE_IS_OPEN`.
int gameFlagTile(Game& game, Vector pos);

void gameHint(Game& game);
