#include "ui/state.h"
#include "ui/command.h"
#include "ui/line-stream.h"
#include "lib/error.h"

#include <iostream>

void printTitle(const char* title) {
    const int SEPARATOR_LEN = 40;
    int len = 0;
    while (title[len] != '\0') {
        len++;
    }
    int padding = (SEPARATOR_LEN - len) / 2;

    for (int i = 0; i < SEPARATOR_LEN; i++) {
        std::cout << "-";
    }
    std::cout << std::endl;

    for (int i = 0; i < padding; i++) {
        std::cout << " ";
    }
    std::cout << title << std::endl;

    for (int i = 0; i < SEPARATOR_LEN; i++) {
        std::cout << "-";
    }
    std::cout << std::endl;
}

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
        printTitle("MENU");
        std::cout << "Type \"help\" for help or \"quit\" to quit." << std::endl;
        break;
    case STATE_GAME:
        printTitle("NEW GAME");
        gamePrint(state.game, state.psettings);
        std::cout << "Type \"help\" for help or \"quit\" to quit." << std::endl;
        std::cout << std::endl;
        break;
    case STATE_GAME_OVER:
        gamePrint(state.game, state.psettings);
        std::cout << std::endl;
        printTitle(state.victory ? "YOU WON!" : "YOU LOST!");
        std::cout << "Type \"help\" for help or \"quit\" to quit." << std::endl;
        break;
    }
    state.id = newStateId;
}

void stateNew(State& state) {
    stateTransition(state, STATE_MENU);
}
void stateDel(State& /*state*/) {}

void execCmdMenu(LineStream& ls, State& state) {
    switch (cmdHelp(ls)) {
    case CMD_STATUS_SUCCESS:
        std::cout << std::endl;
        cmdPrintHelpLine("Here is a list of the available commands:");
        cmdPrintHelpLine("");
        cmdPrintHelpForHelp();
        cmdPrintHelpLine("");
        cmdPrintHelpForQuit();
        cmdPrintHelpLine("");
        cmdPrintHelpForNewGame();
        std::cout << std::endl;
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdNewGame(ls, state.fsettings, state.seed)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_GAME);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdQuit(ls)) {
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
    switch (cmdHelp(ls)) {
    case CMD_STATUS_SUCCESS:
        std::cout << std::endl;
        cmdPrintHelpLine("Here is a list of the available commands:");
        cmdPrintHelpLine("");
        cmdPrintHelpForHelp();
        cmdPrintHelpLine("");
        cmdPrintHelpForQuit();
        cmdPrintHelpLine("");
        cmdPrintHelpForMenu();
        cmdPrintHelpLine("");
        cmdPrintHelpForGameRestart();
        cmdPrintHelpLine("");
        cmdPrintHelpForGameOpenTile();
        cmdPrintHelpLine("");
        cmdPrintHelpForGameFlagTile();
        cmdPrintHelpLine("");
        cmdPrintHelpForGameHint();
        std::cout << std::endl;
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_QUIT);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdMenu(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_MENU);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdGameRestart(ls, state.game, state.fsettings, state.seed)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_GAME);
    case CMD_STATUS_FAIL:
        return;
    }
    if (cmdGameOpenTile(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        printGame = true;
        return;
    }
    if (cmdGameFlagTile(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        printGame = true;
        return;
    }
    if (cmdGameHint(ls, state.game) != CMD_STATUS_WRONG_CMD) {
        printGame = true;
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
        state.victory = !lost;
        stateTransition(state, STATE_GAME_OVER);
        return;
    }
    if (printGame) {
        gamePrint(state.game, PLAYER_SETTINGS_DEFAULT);
        std::cout << std::endl;
    }
}

void execCmdGameOver(LineStream& ls, State& state) {
    switch (cmdHelp(ls)) {
    case CMD_STATUS_SUCCESS:
        std::cout << std::endl;
        cmdPrintHelpLine("Here is a list of the available commands:");
        cmdPrintHelpLine("");
        cmdPrintHelpForHelp();
        cmdPrintHelpLine("");
        cmdPrintHelpForQuit();
        cmdPrintHelpLine("");
        cmdPrintHelpForMenu();
        cmdPrintHelpLine("");
        cmdPrintHelpForGameRestart();
        std::cout << std::endl;
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_QUIT);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdMenu(ls)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_MENU);
    case CMD_STATUS_FAIL:
        return;
    }
    switch (cmdGameRestart(ls, state.game, state.fsettings, state.seed)) {
    case CMD_STATUS_SUCCESS:
        stateTransition(state, STATE_GAME);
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
