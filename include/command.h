#pragma once

#include "input.h"
#include "game.h"

const int CMD_STATUS_SUCCESS = 0;
const int CMD_STATUS_FAIL = 1;
const int CMD_STATUS_WRONG_CMD = 2;

int cmdMenuNewGame(LineStream& ls, FieldSettings& fsettings);
int cmdMenuQuit(LineStream& ls);

int cmdGameHint(LineStream& ls, Game& game);
int cmdGameFlagTile(LineStream& ls, Game& game);
int cmdGameOpenTile(LineStream& ls, Game& game);
int cmdGameQuit(LineStream& ls);

int cmdGameOverQuit(LineStream& ls);
