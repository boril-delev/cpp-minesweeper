#include "state.h"
#include "command.h"
#include "error.h"
#include "input.h"

#include <iostream>

void execCmdMenu(LineStream& ls, State& state) {
    switch (cmdMenuNewGame(ls)) {
    case CMD_STATUS_SUCCESS:
        state.id = STATE_NEW_GAME;
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdMenuQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        state.id = STATE_QUIT;
    case CMD_STATUS_FAIL:
        return;
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
}

void execCmdNewGame(LineStream& ls, State& state) {
    state.id = STATE_GAME;
    state.fsettings = FIELD_SETTINGS_NORMAL;
    // TODO: implement
}

void execCmdGame(LineStream& ls, State& state) {
    if (cmdGameHint(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        return;
    }
    if (cmdGameFlagTile(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        return;
    }
    if (cmdGameOpenTile(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        return;
    }
    switch (cmdGameQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        state.id = STATE_QUIT;
    case CMD_STATUS_FAIL:
        return;
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
}
void afterCmdGame(State& state) {
    if (state.id == STATE_GAME) {
        gamePrint(state.game, PLAYER_SETTINGS_DEFAULT);
        bool won = gameIsWon(state.game);
        bool lost = gameIsLost(state.game);
        if (won || lost) {
            std::cout << (lost ? "YOU LOST!" : "YOU WON!") << std::endl;
            std::cout << std::endl;
            state.id = STATE_GAME_OVER;
        }
    }
}

void execCmdGameOver(LineStream& ls, State& state) {
    switch (cmdMenuQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        state.id = STATE_QUIT;
    case CMD_STATUS_FAIL:
        return;
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
}

void execCmdFromLs(LineStream& ls, State& state) {
    int prevStateId = state.id;
    switch (state.id) {
    case STATE_MENU:
        execCmdMenu(ls, state);
        break;
    case STATE_NEW_GAME:
        execCmdNewGame(ls, state);
        break;
    case STATE_GAME:
        execCmdGame(ls, state);
        afterCmdGame(state);
        break;
    case STATE_GAME_OVER:
        execCmdGameOver(ls, state);
        break;
    }
    if (state.id != prevStateId) {
        switch (prevStateId) {
        case STATE_GAME_OVER:
            gameDel(state.game);
            break;
        }
        switch (state.id) {
        case STATE_MENU:
            // TODO: greet message
            break;
        case STATE_NEW_GAME:
            // TODO: greet message
            break;
        case STATE_GAME:
            gameNew(state.game, state.fsettings, 1);
            gamePrint(state.game, state.psettings);
            // TODO: greet message
            break;
        case STATE_GAME_OVER:
            // TODO: greet message
            break;
        }
    }
}
void stateExecCmd(State& state) {
    if (state.id == STATE_QUIT) {
        return;
    }
    std::cout << "> ";
    LineStream ls;
    switch (lsNew(ls)) {
    case ERR_LS_UNEXPECTED_EOF:
        // TODO: end the game
        return;
    case ERR_LS_LINE_TOO_LONG:
        std::cout << "Error: The line exceeds " << MAX_LINE_LEN << " bytes." << std::endl;
        return;
    }
    lsSkipSpace(ls);
    execCmdFromLs(ls, state);
    lsDel(ls);
}
