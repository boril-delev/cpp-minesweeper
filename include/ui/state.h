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
 * Contains `State` (the program's state - menu, game or game over). It also defines a function for
 * handling a line from `std::cin`.
 *
 */

#pragma once

#include "game/game.h"

const int STATE_MENU = 0;
const int STATE_GAME = 1;
const int STATE_GAME_OVER = 2;

// Represents the program's state.
struct State {
    // One of:
    // - `STATE_MENU`
    // - `STATE_GAME`
    // - `STATE_GAME_OVER`
    int id;
    bool quit;

    PlayerSettings psettings;

    FieldSettings fsettings;
    unsigned long long seed;

    Game game;
    bool victory;
};

void stateNew(State& state);
void stateDel(State& state);

// Reads a line from `std::cin`, executes the command and prints the output.
void stateHandleLine(State& state);
