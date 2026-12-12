#include "field.h"

#include <random>

bool isInBounds(Vector size, Vector pos) {
    return pos.row >= 0 && pos.col >= 0 && pos.row < size.row && pos.col < size.col;
}
int getIndex(Vector size, Vector pos) {
    return size.col * pos.row + pos.col;
}

bool fieldIsInitialized(const Field& field) {
    return field.bombs != nullptr;
}

Vector pickRandomPos(Vector size, std::mt19937& rng) {
    int row = rng() % size.row;
    int col = rng() % size.col;
    return {row, col};
}

void fieldNew(Field& field, const FieldSettings& settings, Vector clickPos) {
    field = {settings.size, new bool[settings.size.row * settings.size.col]{}};
    std::mt19937 rng(settings.seed);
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
    return field.bombs[getIndex(field.size, pos)];
}
void fieldSet(const Field& field, Vector pos, bool bomb) {
    field.bombs[getIndex(field.size, pos)] = bomb;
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
        bombCnt += isInBounds(field.size, adjacentPos) && fieldGet(field, adjacentPos);
    }
    return bombCnt + '0';
}

void pfieldNew(PlayerField& pfield, Vector size) {
    pfield = {size, new char[size.row * size.col]};
    for (int i = 0; i < size.row * size.col; i++) {
        pfield.symbols[i] = '.';
    }
}
void pfieldDel(PlayerField& pfield) {
    delete[] pfield.symbols;
}

char pfieldGet(const PlayerField& pfield, Vector pos) {
    return pfield.symbols[getIndex(pfield.size, pos)];
}
void pfieldSet(const PlayerField& pfield, Vector pos, char symbol) {
    pfield.symbols[getIndex(pfield.size, pos)] = symbol;
}
