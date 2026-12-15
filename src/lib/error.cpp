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
 * Implements two functions which return the minimum and maximum mine count based on the field size.
 *
 */

#include "lib/error.h"

int getMinBombCnt(int tileCnt) {
    return (tileCnt * MIN_BOMB_PERCENT + 99) / 100;
}
int getMaxBombCnt(int tileCnt) {
    return tileCnt * MAX_BOMB_PERCENT / 100;
}
