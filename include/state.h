#pragma once

#include "game.h"
#include "player-field.h"

const int STATE_QUIT = 0;
const int STATE_MENU = 1;
const int STATE_NEW_GAME = 2;
const int STATE_GAME = 3;
const int STATE_GAME_OVER = 4;

struct State {
    int id = STATE_MENU;
    PlayerSettings psettings = PLAYER_SETTINGS_DEFAULT;
    FieldSettings fsettings;
    Game game;
};

void stateExecCmd(State& state);
