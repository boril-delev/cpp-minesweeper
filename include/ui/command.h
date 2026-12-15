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
 * Defines a function for every command and a function for printing every command's description as
 * it appears in the help menu.
 *
 */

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
int cmdClear(LineStream& ls);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdMenu(LineStream& ls);

// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdNewGame(LineStream& ls, Game& game);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdRestartGame(LineStream& ls, Game& game);

// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdOpenTile(LineStream& ls, Game& game);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdFlagTile(LineStream& ls, Game& game);
// Returns `CMD_STATUS_SUCCESS`, `CMD_STATUS_FAIL` or `CMD_STATUS_WRONG_CMD`.
int cmdGameHint(LineStream& ls, Game& game);

const char* const HELP_PREFIX = "| ";

void cmdPrintHelpLine(const char* message);

void cmdPrintHelpForHelp();
void cmdPrintHelpForQuit();
void cmdPrintHelpForClear();
void cmdPrintHelpForMenu();

void cmdPrintHelpForNewGame();
void cmdPrintHelpForNewGameCustom();
void cmdPrintHelpForRestartGame();

void cmdPrintHelpForOpenTile();
void cmdPrintHelpForFlagTile();
void cmdPrintHelpForGameHint();
