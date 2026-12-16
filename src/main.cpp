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
 * File with the main function, which runs the command loop until the player quits.
 *
 */

#include "ui/state.h"

int main() {
    State state;
    stateNew(state);
    while (!state.quit) {
        stateHandleLine(state);
    }
    stateDel(state);
    return 0;
}
