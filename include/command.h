#pragma once

#include "input.h"
#include "game.h"

const int CMD_STATUS_SUCCESS = 0;
const int CMD_STATUS_FAIL = 1;
const int CMD_STATUS_WRONG_CMD = 2;

int cmdMenuNewGame(LineStream& ls, FieldSettings& fsettings, unsigned long long& seed);
int cmdMenuQuit(LineStream& ls);

int cmdGameHint(LineStream& ls, Game& game);
int cmdGameFlagTile(LineStream& ls, Game& game);
int cmdGameOpenTile(LineStream& ls, Game& game);
int cmdGameRestart(LineStream& ls, Game& game, FieldSettings fsettings, unsigned long long seed);
int cmdGameMenu(LineStream& ls);
int cmdGameQuit(LineStream& ls);
