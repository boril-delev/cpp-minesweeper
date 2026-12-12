#include "field.h"

int getIndex(Vector size, Vector pos) {
    return size.col * pos.row + pos.col;
}

void fieldNew(Field& field, Vector size) {
    field = {size, new bool[size.row * size.col]};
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

char fieldGetTileSymbol(const Field& field, Vector pos) {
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
        bombCnt += fieldGet(field, adjacentPos);
    }
    return bombCnt + '0';
}

void pfieldNew(PlayerField& pfield, Vector size) {
    pfield = {size, new char[size.row * size.col]};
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
