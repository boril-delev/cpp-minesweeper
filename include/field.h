#pragma once

#include "settings.h"
#include "vector.h"

struct Field {
    Vector size;
    bool* bombs;
};

Field fieldNew(Vector size);
void fieldDel(Field& field);

bool fieldGet(const Field& field, Vector pos);
void fieldSet(const Field& field, Vector pos, bool bomb);

char fieldGetTileSymbol(const Field& field, Vector pos);

struct PlayerField {
    Vector size;
    // '#' = bomb (only if that tile is open)
    // 'F' = flag
    // '.' = unknown
    // '0' - '8' = number of bombs around
    char* field;
};

PlayerField pfieldNew(Vector size);
void pfieldDel(PlayerField& pfield);

char pfieldGet(const PlayerField& pfield, Vector pos);
void pfieldSet(const PlayerField& pfield, Vector pos, char c);
