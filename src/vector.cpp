#include "vector.h"

bool vecEq(Vector u, Vector v) {
    return u.row == v.row && u.col == v.col;
}
Vector vecAdd(Vector u, Vector v) {
    return {u.row + v.row, u.col + v.col};
}
