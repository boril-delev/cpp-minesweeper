#include "state.h"
#include "command.h"
#include "error.h"
#include "input.h"

#include <iostream>

bool gameIsInitialized(int stateId) {
    return stateId == STATE_GAME || stateId == STATE_GAME_OVER;
}

void stateTransition(State& state, int newStateId) {
    if (gameIsInitialized(state.id) && !gameIsInitialized(newStateId)) {
        gameDel(state.game);
    }
    if (!gameIsInitialized(state.id) && gameIsInitialized(newStateId)) {
        gameNew(state.game, state.fsettings, state.seed);
    }
    switch (newStateId) {
    case STATE_MENU:
        // TODO: greet message
        break;
    case STATE_GAME:
        gamePrint(state.game, state.psettings);
        // TODO: greet message
        break;
    case STATE_GAME_OVER:
        gamePrint(state.game, state.psettings);
        // TODO: greet message
        break;
    }
    state.id = newStateId;
}

void execCmdMenu(LineStream& ls, State& state) {
    switch (cmdMenuNewGame(ls, state.fsettings, state.seed)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_GAME);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdMenuQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_QUIT);
    case CMD_STATUS_FAIL:
        return;
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
}

void execCmdGame(LineStream& ls, State& state, bool& printGame) {
    printGame = false;
    if (cmdGameHint(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        printGame = true;
        return;
    }
    if (cmdGameFlagTile(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        printGame = true;
        return;
    }
    if (cmdGameOpenTile(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        printGame = true;
        return;
    }
    switch (cmdGameRestart(ls, state.game, state.fsettings, state.seed)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_GAME);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdGameMenu(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_MENU);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdGameQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_QUIT);
    case CMD_STATUS_FAIL:
        return;
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    } else {
        std::cout << "Error: Unknown command." << std::endl;
    }
}
void afterCmdGame(State& state, bool printGame) {
    if (state.id != STATE_GAME) {
        return;
    }
    bool won = gameIsWon(state.game);
    bool lost = gameIsLost(state.game);
    if (won || lost) {
        stateTransition(state, STATE_GAME_OVER);
        std::cout << (lost ? "YOU LOST!" : "YOU WON!") << std::endl;
        std::cout << std::endl;
        return;
    }
    if (printGame) {
        gamePrint(state.game, PLAYER_SETTINGS_DEFAULT);
    }
}

void execCmdGameOver(LineStream& ls, State& state) {
    switch (cmdGameRestart(ls, state.game, state.fsettings, state.seed)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_GAME);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdGameMenu(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_MENU);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdGameQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_QUIT);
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
    switch (state.id) {
    case STATE_MENU:
        execCmdMenu(ls, state);
        break;
    case STATE_GAME:
        bool printGame;
        execCmdGame(ls, state, printGame);
        afterCmdGame(state, printGame);
        break;
    case STATE_GAME_OVER:
        execCmdGameOver(ls, state);
        break;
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
        stateTransition(state, STATE_QUIT);
        return;
    case ERR_LS_LINE_TOO_LONG:
        std::cout << "Error: The line exceeds " << MAX_LINE_LEN << " bytes." << std::endl;
        return;
    }
    lsSkipSpace(ls);
    execCmdFromLs(ls, state);
    lsDel(ls);
}
