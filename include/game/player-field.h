#pragma once

#include "lib/vector.h"

struct PlayerSettings {
    char closedSymbol;
    char flaggedSymbol;
    char open0Symbol;
    char openBombSymbol;
};

const PlayerSettings PLAYER_SETTINGS_DEFAULT = {'.', '"', ' ', '#'};

// The field as it is perceived by the player.
struct PlayerField {
    Vector size;
    // - `'c'` = closed tile
    // - `'f'` = flagged tile
    // - `'o'` = open tile
    char** symbols;
};

void pfieldNew(PlayerField& pfield, Vector size);
void pfieldNewCopy(PlayerField& pfield, const PlayerField& from);
void pfieldDel(PlayerField& pfield);

// Returns the number of tiles around `pos` whose symbol is equal to `symbol`.
int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos, char symbol);
// Returns the number of tiles on the field whose symbol is equal to `symbol`.
int pfieldGetCnt(const PlayerField& pfield, char symbol);
