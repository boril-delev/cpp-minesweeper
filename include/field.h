#pragma once

#include "vector.h"
#include "settings.h"

bool isInBounds(Vector size, Vector pos);

// The secret field data - which tiles are bombs.
struct Field {
    Vector size;
    bool* bombs = nullptr;
};

bool fieldIsInitialized(const Field& field);

void fieldNew(Field& field, const FieldSettings& settings, Vector clickPos);
void fieldDel(Field& field);

bool fieldGet(const Field& field, Vector pos);
void fieldSet(const Field& field, Vector pos, bool bomb);

// If the tile is a bomb, returns '#'. Otherwise, returns '0'-'8' depending on how many bombs are around it.
char fieldGetSymbol(const Field& field, Vector pos);

// The field as it is perceived by the player.
struct PlayerField {
    Vector size;
    // - '.' = unopened tile
    // - 'F' = flagged tile
    // - '0'-'8' = opened tile without a bomb; shows number of bombs around
    // - '#' = opened tile with a bomb
    char* symbols;
};

void pfieldNew(PlayerField& pfield, Vector size);
void pfieldDel(PlayerField& pfield);

char pfieldGet(const PlayerField& pfield, Vector pos);
void pfieldSet(const PlayerField& pfield, Vector pos, char symbol);
