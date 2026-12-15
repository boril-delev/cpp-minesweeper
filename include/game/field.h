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
 * Contains `Field` (the hidden mine field) and `FieldSettings` (the field data used for its
 * generation) with some difficulty presets. It also defines some functions for `Field`.
 *
 */

#pragma once

#include "lib/vector.h"

struct FieldSettings {
    Vector size;
    int bombCnt;
};

const FieldSettings FIELD_SETTINGS_EASY   = {{ 9,  9},  10};
const FieldSettings FIELD_SETTINGS_NORMAL = {{16, 16},  40};
const FieldSettings FIELD_SETTINGS_HARD   = {{16, 30},  99};
const FieldSettings FIELD_SETTINGS_EXPERT = {{20, 30}, 130};

// The secret field data - which tiles are bombs.
struct Field {
    Vector size;
    bool** bombs;
};

bool fieldIsInitialized(Field field);

void fieldNew(Field& field, FieldSettings settings, unsigned long long seed, Vector clickPos);
void fieldDel(Field& field);

// If `bomb` is `true`, returns the number of tiles around `pos` which contain a bomb.
// Otherwise, returns the number of tiles around `pos` which do not contain a bomb.
int fieldGetAdjCnt(Field field, Vector pos, bool bomb);
