#pragma once

#include "lib/vector.h"

struct PlayerSettings {
    char closedSymbol;
    char flaggedSymbol;
    char open0Symbol;
    char openBombSymbol;
};

const PlayerSettings PLAYER_SETTINGS_DEFAULT = {'.', '"', ' ', '#'};

const char PFIELD_CLOSED_TILE = 'c';
const char PFIELD_FLAGGED_TILE = 'f';
const char PFIELD_OPEN_TILE = 'o';

// The field as it is perceived by the player.
struct PlayerField {
    Vector size;
    // Each symbol is one of:
    // - `PFIELD_CLOSED_TILE`
    // - `PFIELD_FLAGGED_TILE`
    // - `PFIELD_OPEN_TILE`
    char** symbols;
};

void pfieldNew(PlayerField& pfield, Vector size);
void pfieldNewCopy(PlayerField& pfield, PlayerField from);
void pfieldDel(PlayerField& pfield);

// Returns the number of tiles around `pos` whose symbol is equal to `symbol`.
int pfieldGetAdjCnt(PlayerField pfield, Vector pos, char symbol);
// Returns the number of tiles on the field whose symbol is equal to `symbol`.
int pfieldGetCnt(PlayerField pfield, char symbol);
