#pragma once

struct Vector {
    int row;
    int col;
};

bool vecEq(Vector u, Vector v);
Vector vecAdd(Vector u, Vector v);
