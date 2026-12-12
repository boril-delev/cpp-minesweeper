#pragma once

#include "vector.h"

// Error codes:

const int ERR_NONE = 0;

const int ERR_LS_LINE_TOO_LONG = 1;
const int ERR_LS_UNEXPECTED_EOF = 2;
const int ERR_LS_NOT_A_NUM = 3;
const int ERR_LS_NUM_TOO_LARGE = 4;

const int ERR_GAME_SIZE_TOO_SMALL = 5;
const int ERR_GAME_SIZE_TOO_LARGE = 6;
const int ERR_GAME_TOO_FEW_BOMBS = 7;
const int ERR_GAME_TOO_MANY_BOMBS = 8;

const int ERR_GAME_TILE_OUTSIDE_FIELD = 9;
const int ERR_GAME_OPENED_TILE_IS_FLAGGED = 10;
const int ERR_GAME_OPENED_TILE_IS_OPENED = 11;
const int ERR_GAME_FLAGGED_TILE_IS_OPENED = 12;

// Restrictions:

const int MAX_LINE_LEN = 1000;

const Vector MIN_FIELD_SIZE = {2, 2};
const Vector MAX_FIELD_SIZE = {50, 30};

const int MIN_BOMBS_CNT = 1;
const int MIN_BOMBS_PERCENT = 1;
const int MAX_BOMBS_PERCENT = 50;
