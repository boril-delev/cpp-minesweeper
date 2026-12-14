#include "state.h"

#include <iostream>

int main() {
    State state;
    while (state.id != STATE_QUIT) {
        stateExecCmd(state);
    }
    return 0;
}
