#include "vector.h"

bool vecEq(Vector u, Vector v) {
    return u.row == v.row && u.col == v.col;
}

Vector vecAdd(Vector u, Vector v) {
    return {u.row + v.row, u.col + v.col};
}
Vector vecSub(Vector u, Vector v) {
    return {u.row - v.row, u.col - v.col};
}

int vecIndex(Vector size, Vector pos) {
    return size.col * pos.row + pos.col;
}
bool vecIsInBounds(Vector size, Vector pos) {
    int index = vecIndex(size, pos);
    return index >= 0 && index < size.row * size.col;
}
