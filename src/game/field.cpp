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
 * Implements the helper functions for the `Field` struct.
 *
 */

#include "game/field.h"

#include <random>

Vector pickRandomPos(Vector size, std::mt19937& rng) {
    int row = rng() % size.row;
    int col = rng() % size.col;
    return {row, col};
}

void fieldNew(Field& field, FieldSettings settings, unsigned long long seed, Vector clickPos) {
    field.isInitialized = true;
    field.size = settings.size;
    field.bombs = new bool*[field.size.row];
    for (int row = 0; row < field.size.row; row++) {
        field.bombs[row] = new bool[field.size.col];
        for (int col = 0; col < field.size.col; col++) {
            field.bombs[row][col] = false;
        }
    }
    std::mt19937 rng((unsigned int)seed);
    int bombCnt = 0;
    while (bombCnt < settings.bombCnt) {
        Vector bombPos = pickRandomPos(field.size, rng);
        if (vecEq(bombPos, clickPos) || field.bombs[bombPos.row][bombPos.col]) {
            continue;
        }
        field.bombs[bombPos.row][bombPos.col] = true;
        bombCnt++;
    }
}
void fieldDel(Field& field) {
    if (field.isInitialized) {
        for (int row = 0; row < field.size.row; row++) {
            delete[] field.bombs[row];
        }
        delete[] field.bombs;
        field.isInitialized = false;
    }
}

int fieldGetAdjCnt(Field field, Vector pos, bool bomb) {
    int cnt = 0;
    for (int i = 0; i < ADJ_TILE_OFFSET_CNT; i++) {
        Vector adjPos = vecAdd(pos, ADJ_TILE_OFFSETS[i]);
        if (!vecIsInBounds(field.size, adjPos)) {
            continue;
        }
        cnt += field.bombs[adjPos.row][adjPos.col] == bomb;
    }
    return cnt;
}
