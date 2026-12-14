#pragma once

#include "ui/line-stream.h"
#include "game/game.h"

const int CMD_STATUS_SUCCESS = 0;
const int CMD_STATUS_FAIL = 1;
const int CMD_STATUS_WRONG_CMD = 2;


int cmdHelp(LineStream& ls);
int cmdQuit(LineStream& ls);
int cmdMenu(LineStream& ls);

int cmdNewGame(LineStream& ls, FieldSettings& fsettings, unsigned long long& seed);

int cmdGameRestart(LineStream& ls, Game& game, FieldSettings fsettings, unsigned long long seed);
int cmdGameOpenTile(LineStream& ls, Game& game);
int cmdGameFlagTile(LineStream& ls, Game& game);
int cmdGameHint(LineStream& ls, Game& game);

const char* const HELP_PREFIX = "| ";

void cmdPrintInfoLine(const char* message);

void cmdPrintInfoHelp();
void cmdPrintInfoQuit();
void cmdPrintInfoMenu();

void cmdPrintInfoNewGame();

void cmdPrintInfoGameRestart();
void cmdPrintInfoGameOpenTile();
void cmdPrintInfoGameFlagTile();
void cmdPrintInfoGameHint();
