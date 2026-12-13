#include "player-field.h"

void pfieldNew(PlayerField& pfield, Vector size) {
    pfield = {size, new char[size.row * size.col]};
    for (int i = 0; i < size.row * size.col; i++) {
        pfield.symbols[i] = 'c';
    }
}
void pfieldDel(PlayerField& pfield) {
    delete[] pfield.symbols;
}

char pfieldGet(const PlayerField& pfield, Vector pos) {
    return pfield.symbols[vecIndex(pfield.size, pos)];
}
void pfieldSet(const PlayerField& pfield, Vector pos, char symbol) {
    pfield.symbols[vecIndex(pfield.size, pos)] = symbol;
}

int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos) {
    int cnt = 0;
    for (int i = 0; i < ADJ_OFFSET_CNT; i++) {
        Vector adjacentPos = vecAdd(pos, ADJ_OFFSETS[i]);
        cnt += vecIsInBounds(pfield.size, adjacentPos);
    }
    return cnt;
}
int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos, char symbol) {
    int cnt = 0;
    for (int i = 0; i < ADJ_OFFSET_CNT; i++) {
        Vector adjacentPos = vecAdd(pos, ADJ_OFFSETS[i]);
        cnt += vecIsInBounds(pfield.size, adjacentPos) && pfieldGet(pfield, adjacentPos) == symbol;
    }
    return cnt;
}
