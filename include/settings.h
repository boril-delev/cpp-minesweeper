#pragma once

#include "vector.h"

struct PlayerSettings {
    char unopenedSymbol;
    char flaggedSymbol;
    char opened0Symbol;
    char openedBombSymbol;
};

const PlayerSettings DEFAULT_PLAYER_SETTINGS = {'.', 'F', ' ', '#'};

struct FieldSettings {
    Vector size;
    int bombCnt;
    unsigned long long seed;
};

const FieldSettings FIELD_SETTINGS_EASY   = {{ 9,  9},  10};
const FieldSettings FIELD_SETTINGS_NORMAL = {{16, 16},  40};
const FieldSettings FIELD_SETTINGS_HRAD   = {{30, 16},  99};
const FieldSettings FIELD_SETTINGS_EXPERT = {{30, 20}, 130};
