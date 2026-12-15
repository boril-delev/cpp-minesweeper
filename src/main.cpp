#include "ui/state.h"

int main() {
    State state;
    stateNew(state);
    while (!state.quit) {
        stateHandleCmd(state);
    }
    stateDel(state);
    return 0;
}
