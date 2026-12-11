#include "vector.h"

Vector vecAdd(Vector u, Vector v) {
    return {u.row + v.row, u.col + v.col};
}
