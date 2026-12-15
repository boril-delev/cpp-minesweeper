#pragma once

#include "game/game.h"

const int STATE_MENU = 0;
const int STATE_GAME = 1;
const int STATE_GAME_OVER = 2;

struct State {
    // One of:
    // - `STATE_MENU`
    // - `STATE_GAME`
    // - `STATE_GAME_OVER`
    int id;

    bool quit;
    bool print;
    bool newGame;
    bool delGame;

    PlayerSettings psettings;

    FieldSettings fsettings;
    unsigned long long seed;

    Game game;
    bool victory;
};

void stateNew(State& state);
void stateDel(State& state);

// Reads and executes a command from `std::cin`.
void stateHandleCmd(State& state);
