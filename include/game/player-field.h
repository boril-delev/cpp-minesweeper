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
 * Contains `PlayerField` (the player's interactions with the field - open, closed or flagged tiles)
 * and `PlayerSettings` (how the field is displayed). It also defines some functions for
 * `PlayerField`.
 *
 */

#pragma once

#include "lib/vector.h"

// Controls how the field is displayed.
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

// The field containing the player's interaction with each tile - open, closed or flagged.
struct PlayerField {
    Vector size;
    // Each symbol is one of:
    // - `PFIELD_CLOSED_TILE`
    // - `PFIELD_FLAGGED_TILE`
    // - `PFIELD_OPEN_TILE`
    char** symbols;
};

// Sets all tiles to closed.
void pfieldNew(PlayerField& pfield, Vector size);
// Copies another field.
void pfieldNewCopy(PlayerField& pfield, PlayerField from);
void pfieldDel(PlayerField& pfield);

// Returns the number of tiles around `pos` whose symbol is equal to `symbol`.
int pfieldGetAdjCnt(PlayerField pfield, Vector pos, char symbol);
// Returns the number of tiles on the field whose symbol is equal to `symbol`.
int pfieldGetCnt(PlayerField pfield, char symbol);
