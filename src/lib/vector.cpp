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
 * Implements the helper functions for the `Vector` struct.
 *
 */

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

bool vecIsInBounds(Vector size, Vector pos) {
    return pos.row >= 0 && pos.col >= 0 && pos.row < size.row && pos.col < size.col;
}
