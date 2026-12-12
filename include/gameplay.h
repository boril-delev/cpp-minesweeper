#pragma once

#include "field.h"
#include "player-field.h"

struct Game {
    FieldSettings settings;
    Field field;
    PlayerField pfield;
};

// Returns `ERR_NONE`, `ERR_GAME_SIZE_TOO_SMALL`, `ERR_GAME_SIZE_TOO_LARGE`, `ERR_GAME_TOO_FEW_BOMBS` or `ERR_GAME_TOO_MANY_BOMBS`.
int gameStateNew(Game& game, const FieldSettings settings);
void gameStateDel(Game& game);

void print(const Game& game, const PlayerSettings& psettings);

// Returns `ERR_NONE`, `ERR_GAME_TILE_OUTSIDE_FIELD`, `ERR_GAME_OPENED_TILE_IS_FLAGGED` or `ERR_GAME_OPENED_TILE_IS_OPENED`.
int gameOpenTile(Game& game, Vector pos);
// Returns `ERR_NONE`, `ERR_GAME_TILE_OUTSIDE_FIELD` or `ERR_GAME_FLAGGED_TILE_IS_OPENED`.
int gameFlagTile(Game& game, Vector pos);
