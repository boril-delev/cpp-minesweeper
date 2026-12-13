#include "field.h"

#include <random>

bool fieldIsInitialized(const Field& field) {
    return field.bombs != nullptr;
}

Vector pickRandomPos(Vector size, std::mt19937& rng) {
    int row = rng() % size.row;
    int col = rng() % size.col;
    return {row, col};
}

void fieldNew(Field& field, const FieldSettings& settings, unsigned long long seed, Vector clickPos) {
    field = {settings.size, new bool[settings.size.row * settings.size.col]{}};
    std::mt19937 rng(seed);
    int bombCnt = 0;
    while (bombCnt < settings.bombCnt) {
        Vector bombPos = pickRandomPos(settings.size, rng);
        if (vecEq(bombPos, clickPos) || fieldGet(field, bombPos)) {
            continue;
        }
        fieldSet(field, bombPos, true);
        bombCnt++;
    }
}
void fieldDel(Field& field) {
    delete[] field.bombs;
}

bool fieldGet(const Field& field, Vector pos) {
    return field.bombs[vecIndex(field.size, pos)];
}
void fieldSet(const Field& field, Vector pos, bool bomb) {
    field.bombs[vecIndex(field.size, pos)] = bomb;
}

char fieldGetSymbol(const Field& field, Vector pos) {
    if (fieldGet(field, pos)) {
        return '#';
    }
    const int ADJACENT_CNT = 8;
    const Vector adjacentOffsets[8] = {
        {-1, -1}, {-1,  0}, {-1,  1},
        { 0, -1},           { 0,  1},
        { 1, -1}, { 1,  0}, { 1,  1},
    };
    int bombCnt = 0;
    for (int i = 0; i < ADJACENT_CNT; i++) {
        Vector adjacentPos = vecAdd(pos, adjacentOffsets[i]);
        bombCnt += vecIsInBounds(field.size, adjacentPos) && fieldGet(field, adjacentPos);
    }
    return bombCnt + '0';
}
