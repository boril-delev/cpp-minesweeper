#pragma once

#include "game.h"
#include "player-field.h"

const int STATE_QUIT = 0;
const int STATE_MENU = 1;
const int STATE_GAME = 2;
const int STATE_GAME_OVER = 3;


struct State {
    int id = STATE_MENU;
    PlayerSettings psettings = PLAYER_SETTINGS_DEFAULT;
    
    FieldSettings fsettings;
    unsigned long long seed;
    Game game;
};

void stateExecCmd(State& state);
