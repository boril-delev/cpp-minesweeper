#include "ui/state.h"

int main() {
    State state;
    stateNew(state);
    while (state.id != STATE_QUIT) {
        stateExecCmd(state);
    }
    stateDel(state);
    return 0;
}
