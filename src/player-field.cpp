#include "player-field.h"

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
    return pfield.symbols[vecIndex(pfield.size, pos)];
}
void pfieldSet(const PlayerField& pfield, Vector pos, char symbol) {
    pfield.symbols[vecIndex(pfield.size, pos)] = symbol;
}

bool pfieldIsOpened(char tile) {
    return tile != '.' && tile != '#' && tile != 'F';
}
