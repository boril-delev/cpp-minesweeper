#include "input.h"
#include "error.h"
#include "command.h"

#include <iostream>

// Returns true if the game is to continue.
bool handleLine(Game& game) {
    LineStream ls;
    switch (lsNew(ls)) {
    case ERR_LS_UNEXPECTED_EOF:
        return false;
    case ERR_LS_LINE_TOO_LONG:
        std::cout << "Error: The line exceeds " << MAX_LINE_LEN << " bytes." << std::endl;
        return true;
    }
    lsSkipSpace(ls);
    bool continueGame = cmdGameAny(ls, game);
    lsDel(ls);
    return continueGame;
}

int main() {
    Game game;
    gameNew(game, FIELD_SETTINGS_EASY, 5);
    while (true) {
        gamePrint(game, PLAYER_SETTINGS_DEFAULT);
        bool won = gameIsWon(game);
        bool lost = gameIsLost(game);
        if (won || lost) {
            std::cout << (lost ? "YOU LOST!" : "YOU WON!") << std::endl;
            std::cout << std::endl;
            break;
        }
        bool continueGame = handleLine(game);
        std::cout << std::endl;
        if (!continueGame) {
            break;
        }
    }
    gameDel(game);
    return 0;
}
