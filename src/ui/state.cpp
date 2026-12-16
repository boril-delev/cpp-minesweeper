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
 * Implements some helper functions for the UI (clearing the screen, printing a title, etc.) and for
 * each command's impact on `State`.
 *
 */

#include "ui/state.h"
#include "ui/command.h"
#include "ui/line-stream.h"
#include "lib/error.h"

#include <iostream>

void clearScreen() {
    std::cout << "\x1B[2J\x1B[H";
    std::cout.flush();
}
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
void printHelpHint(bool hintForNewGame) {
    std::cout << "Type \"help\" for help";
    if (hintForNewGame) {
        std::cout << ", \"newgame\" for a new game";
    }
    std::cout << " or \"quit\" to quit." << std::endl;
}
// Reprints the screen.
void print(State state) {
    clearScreen();
    switch (state.id) {
    case STATE_MENU:
        printTitle("MENU");
        printHelpHint(true);
        break;
    case STATE_GAME:
        printTitle("GAME");
        gamePrint(state.game, state.psettings);
        printHelpHint(false);
        break;
    case STATE_GAME_OVER:
        printTitle("GAME");
        gamePrint(state.game, state.psettings);
        std::cout << std::endl;
        printTitle(state.victory ? "YOU WON!" : "YOU LOST!");
        printHelpHint(true);
        break;
    }
    std::cout << std::endl;
}

void handleGameOver(State& state) {
    bool won = gameIsWon(state.game);
    bool lost = gameIsLost(state.game);
    if (won || lost) {
        state.id = STATE_GAME_OVER;
        state.victory = !lost;
        print(state);
        return;
    }
}

void execHelpCmd(State& state);

// The following functions return true if the command is considered executed.

bool handleHelpCmd(State& state, LineStream& ls) {
    switch (cmdHelp(ls)) {
    case CMD_STATUS_SUCCESS:
        std::cout << std::endl;
        execHelpCmd(state);
        std::cout << std::endl;
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleQuitCmd(State& state, LineStream& ls) {
    switch (cmdQuit(ls)) {
    case CMD_STATUS_SUCCESS:
        gameDel(state.game);
        clearScreen();
        state.quit = true;
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleClearCmd(State& state, LineStream& ls) {
    switch (cmdClear(ls)) {
    case CMD_STATUS_SUCCESS:
        print(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleNewGameCmd(State& state, LineStream& ls) {
    switch (cmdNewGame(ls, state.game)) {
    case CMD_STATUS_SUCCESS:
        state.id = STATE_GAME;
        print(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleMenuCmd(State& state, LineStream& ls) {
    switch (cmdMenu(ls)) {
    case CMD_STATUS_SUCCESS:
        gameDel(state.game);
        state.id = STATE_MENU;
        print(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleRestartGameCmd(State& state, LineStream& ls) {
    switch (cmdRestartGame(ls, state.game)) {
    case CMD_STATUS_SUCCESS:
        state.id = STATE_GAME;
        print(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleOpenTileCmd(State& state, LineStream& ls) {
    switch (cmdOpenTile(ls, state.game)) {
    case CMD_STATUS_SUCCESS:
        print(state);
        handleGameOver(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleFlagTileCmd(State& state, LineStream& ls) {
    switch (cmdFlagTile(ls, state.game)) {
    case CMD_STATUS_SUCCESS:
        print(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}
bool handleGameHintCmd(State& state, LineStream& ls) {
    switch (cmdGameHint(ls, state.game)) {
    case CMD_STATUS_SUCCESS:
        print(state);
        handleGameOver(state);
        // FALLTHROUGH
    case CMD_STATUS_FAIL:
        return true;
    }
    return false;
}

void execHelpCmd(State& state) {
    cmdPrintHelpLine("Here is a list of the available commands:");
    cmdPrintHelpLine("");
    cmdPrintHelpForHelp();
    cmdPrintHelpLine("");
    cmdPrintHelpForQuit();
    cmdPrintHelpLine("");
    cmdPrintHelpForClear();
    if (state.id == STATE_GAME || state.id == STATE_GAME_OVER) {
        cmdPrintHelpLine("");
        cmdPrintHelpForMenu();
    }
    cmdPrintHelpLine("");
    cmdPrintHelpForNewGame();
    cmdPrintHelpLine("");
    cmdPrintHelpForNewGameCustom();
    if (state.id == STATE_GAME || state.id == STATE_GAME_OVER) {
        cmdPrintHelpLine("");
        cmdPrintHelpForRestartGame();
    }
    if (state.id == STATE_GAME) {
        cmdPrintHelpLine("");
        cmdPrintHelpForOpenTile();
        cmdPrintHelpLine("");
        cmdPrintHelpForFlagTile();
        cmdPrintHelpLine("");
        cmdPrintHelpForGameHint();
    }
}
void handleCmd(State& state, LineStream& ls) {
    if (handleHelpCmd(state, ls)) {
        return;
    }
    if (handleQuitCmd(state, ls)) {
        return;
    }
    if (handleClearCmd(state, ls)) {
        return;
    }
    if (handleNewGameCmd(state, ls)) {
        return;
    }
    if (state.id == STATE_GAME || state.id == STATE_GAME_OVER) {
        if (handleRestartGameCmd(state, ls)) {
            return;
        }
        if (handleMenuCmd(state, ls)) {
            return;
        }
    }
    if (state.id == STATE_GAME) {
        if (handleOpenTileCmd(state, ls)) {
            return;
        }
        if (handleFlagTileCmd(state, ls)) {
            return;
        }
        if (handleGameHintCmd(state, ls)) {
            return;
        }
    }
    if (lsIsAtEnd(ls)) {
        std::cout << "Error: Empty input." << std::endl;
    }
    else {
        std::cout << "Error: Unknown command." << std::endl;
    }
}

void stateNew(State& state) {
    state.id = STATE_MENU;
    state.quit = false;
    state.psettings = PLAYER_SETTINGS_DEFAULT;
    print(state);
}
void stateDel(State& /*state*/) {
    // State owns no dynamic memory, so there is nothing to free
}

void stateHandleLine(State& state) {
    std::cout << "> ";
    LineStream ls;
    switch (lsNew(ls)) {
    case ERR_LS_UNEXPECTED_EOF:
        lsNewFromStr(ls, "quit");
        break;
    case ERR_LS_LINE_TOO_LONG:
        std::cout << "Error: The line exceeds " << MAX_LINE_LEN << " bytes." << std::endl;
        return;
    }
    lsSkipSpace(ls);
    handleCmd(state, ls);
    lsDel(ls);
}
