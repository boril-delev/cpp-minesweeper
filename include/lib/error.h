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
 * Contains error codes and limits for the input, field size and mine count.
 *
 */

#pragma once

#include "lib/vector.h"

// Error codes:

const int ERR_NONE = 0;

const int ERR_LS_LINE_TOO_LONG = 1;
const int ERR_LS_UNEXPECTED_EOF = 2;
const int ERR_LS_NOT_A_NUM = 3;
const int ERR_LS_NUM_TOO_LARGE = 4;
const int ERR_LS_TRAIL_AFTER_NUM = 5;

const int ERR_GAME_SIZE_TOO_SMALL = 6;
const int ERR_GAME_SIZE_TOO_LARGE = 7;
const int ERR_GAME_TOO_FEW_BOMBS = 8;
const int ERR_GAME_TOO_MANY_BOMBS = 9;

const int ERR_GAME_TILE_OUTSIDE_FIELD = 10;
const int ERR_GAME_OPEN_TILE_IS_FLAGGED = 11;
const int ERR_GAME_FLAGGED_TILE_IS_OPEN = 12;

// Restrictions:

const int MAX_LINE_LEN = 1000;
const int MAX_SCANNED_INT = 1000000;

const Vector MIN_FIELD_SIZE = {2, 2};
const Vector MAX_FIELD_SIZE = {50, 30};

const int MIN_BOMB_PERCENT = 1;
const int MAX_BOMB_PERCENT = 50;

int getMinBombCnt(int tileCnt);
int getMaxBombCnt(int tileCnt);
