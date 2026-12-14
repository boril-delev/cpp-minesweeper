#include "game/player-field.h"

void pfieldNew(PlayerField& pfield, Vector size) {
    pfield.size = size;
    pfield.symbols = new char*[pfield.size.row];
    for (int row = 0; row < pfield.size.row; row++) {
        pfield.symbols[row] = new char[pfield.size.col];
        for (int col = 0; col < pfield.size.col; col++) {
            pfield.symbols[row][col] = 'c';
        }
    }
}
void pfieldNewCopy(PlayerField& pfield, const PlayerField& from) {
    pfield.size = from.size;
    pfield.symbols = new char*[pfield.size.row];
    for (int row = 0; row < pfield.size.row; row++) {
        pfield.symbols[row] = new char[pfield.size.col];
        for (int col = 0; col < pfield.size.col; col++) {
            pfield.symbols[row][col] = from.symbols[row][col];
        }
    }
}
void pfieldDel(PlayerField& pfield) {
    for (int row = 0; row < pfield.size.row; row++) {
        delete[] pfield.symbols[row];
    }
    delete[] pfield.symbols;
}

int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos, char symbol) {
    int cnt = 0;
    for (int i = 0; i < ADJ_OFFSET_CNT; i++) {
        Vector adjPos = vecAdd(pos, ADJ_OFFSETS[i]);
        cnt += vecIsInBounds(pfield.size, adjPos) && pfield.symbols[adjPos.row][adjPos.col] == symbol;
    }
    return cnt;
}
int pfieldGetCnt(const PlayerField& pfield, char symbol) {
    int cnt = 0;
    for (int row = 0; row < pfield.size.row; row++) {
        for (int col = 0; col < pfield.size.col; col++) {
            cnt += pfield.symbols[row][col] == symbol;
        }
    }
    return cnt;
}
