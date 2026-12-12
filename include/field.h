#pragma once

#include "vector.h"

// The field data - which tiles are bombs.
struct Field {
    Vector size;
    bool* bombs;
};

void fieldNew(Field& field, Vector size);
void fieldDel(Field& field);

bool fieldGet(const Field& field, Vector pos);
void fieldSet(const Field& field, Vector pos, bool bomb);

// If the tile is a bomb, returns '#'. Otherwise, returns '0'-'8' depending on how many bombs are around it.
char fieldGetTileSymbol(const Field& field, Vector pos);

// The field as it is perceived by the player.
struct PlayerField {
    Vector size;
    // '#' = bomb (only if that tile is open)
    // 'F' = flag
    // '.' = unknown
    // '0'-'8' = number of bombs around
    char* field;
};

void pfieldNew(PlayerField& pfield, Vector size);
void pfieldDel(PlayerField& pfield);

char pfieldGet(const PlayerField& pfield, Vector pos);
void pfieldSet(const PlayerField& pfield, Vector pos, char c);
