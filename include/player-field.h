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
    // - 'c' = closed tile
    // - 'f' = flagged tile
    // - 'o' = open tile
    char* symbols;
};

void pfieldNew(PlayerField& pfield, Vector size);
void pfieldDel(PlayerField& pfield);

char pfieldGet(const PlayerField& pfield, Vector pos);
void pfieldSet(const PlayerField& pfield, Vector pos, char symbol);

int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos);
int pfieldGetAdjCnt(const PlayerField& pfield, Vector pos, char symbol);
