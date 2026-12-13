#pragma once

#include "vector.h"

struct PlayerSettings {
    char unopenedSymbol;
    char flaggedSymbol;
    char opened0Symbol;
    char openedBombSymbol;
};

const PlayerSettings PLAYER_SETTINGS_DEFAULT = {'.', '_', ' ', '#'};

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

bool pfieldIsOpened(char tile);
