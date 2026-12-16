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
 * Contains `Vector` (2D vector with `row` and `col` instead of `x` and `y`) and a list of adjacent
 * tile offsets. It also defines some functions for `Vector`.
 *
 */

#pragma once

struct Vector {
    int row;
    int col;
};

// True if the vectors are equal.
bool vecEq(Vector u, Vector v);

// Adds vectors.
Vector vecAdd(Vector u, Vector v);
// Subtracts vectors.
Vector vecSub(Vector u, Vector v);

bool vecIsInBounds(Vector size, Vector pos);

const int ADJ_TILE_OFFSET_CNT = 8;
const Vector ADJ_TILE_OFFSETS[ADJ_TILE_OFFSET_CNT] = {
    {-1, -1}, {-1,  0}, {-1,  1},
    { 0, -1},           { 0,  1},
    { 1, -1}, { 1,  0}, { 1,  1},
};
