#include "lib/error.h"

int getMinBombCnt(int tileCnt) {
    return (tileCnt * MIN_BOMB_PERCENT + 99) / 100;
}
int getMaxBombCnt(int tileCnt) {
    return tileCnt * MAX_BOMB_PERCENT / 100;
}
