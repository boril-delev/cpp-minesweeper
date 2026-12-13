#pragma once

#include "vector.h"

struct FieldSettings {
    Vector size;
    int bombCnt;
};

const FieldSettings FIELD_SETTINGS_EASY   = {{ 9,  9},  10};
const FieldSettings FIELD_SETTINGS_NORMAL = {{16, 16},  40};
const FieldSettings FIELD_SETTINGS_HRAD   = {{16, 30},  99};
const FieldSettings FIELD_SETTINGS_EXPERT = {{20, 30}, 130};


// The secret field data - which tiles are bombs.
struct Field {
    Vector size;
    bool* bombs = nullptr;
};

bool fieldIsInitialized(const Field& field);

void fieldNew(Field& field, const FieldSettings& settings, unsigned long long seed, Vector clickPos);
void fieldDel(Field& field);

bool fieldGet(const Field& field, Vector pos);
void fieldSet(const Field& field, Vector pos, bool bomb);

// If the tile is a bomb, returns '#'. Otherwise, returns '0'-'8' depending on how many bombs are around it.
char fieldGetSymbol(const Field& field, Vector pos);
