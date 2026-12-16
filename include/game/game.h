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
 * Contains `Game` (the game state). It also defines some functions for `Game` including the
 * possible actions (opening and flagging a tile and getting a hint) and win/lose conditions.
 *
 */

#pragma once

#include "game/field.h"
#include "game/player-field.h"

struct Game {
    bool isInitialized = false;
    FieldSettings fsettings;
    unsigned long long seed;
    Field field;
    PlayerField pfield;
};

// Returns `ERR_NONE`, `ERR_GAME_SIZE_TOO_SMALL`, `ERR_GAME_SIZE_TOO_LARGE`,
// `ERR_GAME_TOO_FEW_BOMBS` or `ERR_GAME_TOO_MANY_BOMBS`. Sets `game.isInitialized` to `true`.
int gameNew(Game& game, FieldSettings fsettings, unsigned long long seed);
// If `game.isInitialized` is `false`, it does nothing. Otherwise, it frees the memory and sets
// `game.isInitialized` to `false`.
void gameDel(Game& game);

bool gameIsWon(Game game);
bool gameIsLost(Game game);

void gamePrint(Game game, PlayerSettings psettings);

// Returns `ERR_NONE`, `ERR_GAME_TILE_OUTSIDE_FIELD` or `ERR_GAME_OPEN_TILE_IS_FLAGGED`.
int gameOpenTile(Game& game, Vector pos);
// Returns `ERR_NONE`, `ERR_GAME_TILE_OUTSIDE_FIELD` or `ERR_GAME_FLAGGED_TILE_IS_OPEN`.
int gameFlagTile(Game& game, Vector pos);

void gameHint(Game& game);
