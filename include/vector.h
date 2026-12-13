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
