#pragma once

#include "vector.h"

struct PlayerSettings {
    char closedSymbol;
    char flaggedSymbol;
    char open0Symbol;
    char openBombSymbol;
};

const PlayerSettings PLAYER_SETTINGS_DEFAULT = {'.', '_', ' ', '#'};

// The field as it is perceived by the player.
struct PlayerField {
    Vector size;
    // - '.' = closed tile
    // - 'F' = flagged tile
    // - '0'-'8' = open tile without a bomb; shows number of bombs around
    // - '#' = open tile with a bomb
    char* symbols;
};

void pfieldNew(PlayerField& pfield, Vector size);
void pfieldDel(PlayerField& pfield);

char pfieldGet(const PlayerField& pfield, Vector pos);
void pfieldSet(const PlayerField& pfield, Vector pos, char symbol);

bool pfieldIsOpen(char tile);
