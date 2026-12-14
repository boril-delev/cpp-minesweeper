#pragma once

#include "ui/line-stream.h"
#include "game/game.h"

const int CMD_STATUS_SUCCESS = 0;
const int CMD_STATUS_FAIL = 1;
const int CMD_STATUS_WRONG_CMD = 2;

// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdHelp(LineStream& ls);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdQuit(LineStream& ls);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdMenu(LineStream& ls);

// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdNewGame(LineStream& ls, FieldSettings& fsettings, unsigned long long& seed);

// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdGameRestart(LineStream& ls, Game& game, FieldSettings fsettings, unsigned long long seed);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdGameOpenTile(LineStream& ls, Game& game);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdGameFlagTile(LineStream& ls, Game& game);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdGameHint(LineStream& ls, Game& game);

const char* const HELP_PREFIX = "| ";

void cmdPrintHelpLine(const char* message);

void cmdPrintHelpForHelp();
void cmdPrintHelpForQuit();
void cmdPrintHelpForMenu();

void cmdPrintHelpForNewGame();

void cmdPrintHelpForGameRestart();
void cmdPrintHelpForGameOpenTile();
void cmdPrintHelpForGameFlagTile();
void cmdPrintHelpForGameHint();
