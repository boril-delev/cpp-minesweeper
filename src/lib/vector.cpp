#include "lib/vector.h"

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
    return pos.row >= 0 && pos.col >= 0 && pos.row < size.row && pos.col < size.col;
}
