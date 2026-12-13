#pragma once

#include "input.h"
#include "game.h"

// Return true if the command is to be considered executed (even if there is an error).
bool cmdGameHint(LineStream& ls, Game& game);
// Return true if the command is to be considered executed (even if there is an error).
bool cmdGameFlagTile(LineStream& ls, Game& game);
// Return true if the command is to be considered executed (even if there is an error).
bool cmdGameOpenTile(LineStream& ls, Game& game);

// Returns true if the game is to continue.
bool cmdGameAny(LineStream& ls, Game& game);
