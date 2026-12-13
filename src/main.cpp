#include "input.h"
#include "error.h"
#include "command.h"

#include <iostream>
#include <random>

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
    cmdGameAny(ls, game);
    lsDel(ls);
    return true;
}

int main() {
    Game game;
    gameNew(game, FIELD_SETTINGS_NORMAL, 1);
    gamePrint(game, PLAYER_SETTINGS_DEFAULT);
    while (handleLine(game)) {
        gamePrint(game, PLAYER_SETTINGS_DEFAULT);
    }
    gameDel(game);
    return 0;
}
