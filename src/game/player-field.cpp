#include "game/player-field.h"

void pfieldNew(PlayerField& pfield, Vector size) {
    pfield = {size, new char[size.row * size.col]};
    for (int i = 0; i < size.row * size.col; i++) {
        pfield.symbols[i] = 'c';
    }
}
void pfieldNewCopy(PlayerField& pfield, const PlayerField& from) {
    Vector size = from.size;
    pfield = {size, new char[size.row * size.col]};
    for (int i = 0; i < size.row * size.col; i++) {
        pfield.symbols[i] = from.symbols[i];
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

int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos, char symbol) {
    int cnt = 0;
    for (int i = 0; i < ADJ_OFFSET_CNT; i++) {
        Vector adjPos = vecAdd(pos, ADJ_OFFSETS[i]);
        cnt += vecIsInBounds(pfield.size, adjPos) && pfieldGet(pfield, adjPos) == symbol;
    }
    return cnt;
}
int pfieldGetCnt(const PlayerField& pfield, char symbol) {
    int cnt = 0;
    for (int row = 0; row < pfield.size.row; row++) {
        for (int col = 0; col < pfield.size.col; col++) {
            cnt += pfieldGet(pfield, {row, col}) == symbol;
        }
    }
    return cnt;
}
