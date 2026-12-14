#pragma once

struct Vector {
    int row;
    int col;
};

bool vecEq(Vector u, Vector v);

Vector vecAdd(Vector u, Vector v);
Vector vecSub(Vector u, Vector v);

int vecIndex(Vector size, Vector pos);
bool vecIsInBounds(Vector size, Vector pos);

const int ADJ_OFFSET_CNT = 8;
const Vector ADJ_OFFSETS[ADJ_OFFSET_CNT] = {
    {-1, -1}, {-1,  0}, {-1,  1},
    { 0, -1},           { 0,  1},
    { 1, -1}, { 1,  0}, { 1,  1},
};
