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
 * Implements the helper functions for the `PlayerField` struct.
 *
 */

#include "game/player-field.h"

void pfieldNew(PlayerField& pfield, Vector size) {
    pfield.size = size;
    pfield.symbols = new char*[pfield.size.row];
    for (int row = 0; row < pfield.size.row; row++) {
        pfield.symbols[row] = new char[pfield.size.col];
        for (int col = 0; col < pfield.size.col; col++) {
            pfield.symbols[row][col] = PFIELD_CLOSED_TILE;
        }
    }
}
void pfieldNewCopy(PlayerField& pfield, PlayerField from) {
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

int pfieldGetAdjCnt(PlayerField pfield, Vector pos, char symbol) {
    int cnt = 0;
    for (int i = 0; i < ADJ_TILE_OFFSET_CNT; i++) {
        Vector adjPos = vecAdd(pos, ADJ_TILE_OFFSETS[i]);
        if (!vecIsInBounds(pfield.size, adjPos)) {
            continue;
        }
        cnt += pfield.symbols[adjPos.row][adjPos.col] == symbol;
    }
    return cnt;
}
int pfieldGetCnt(PlayerField pfield, char symbol) {
    int cnt = 0;
    for (int row = 0; row < pfield.size.row; row++) {
        for (int col = 0; col < pfield.size.col; col++) {
            cnt += pfield.symbols[row][col] == symbol;
        }
    }
    return cnt;
}
