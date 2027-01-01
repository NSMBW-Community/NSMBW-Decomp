#pragma once

namespace daPyLabel {

/// @brief The identifiers for each player type.
enum Type_e {
    MARIO,
    LUIGI,
    YELLOW_TOAD,
    BLUE_TOAD,
    TYPE_COUNT
};

/// @brief The identifiers for each powerup.
enum Mode_e {
    NORMAL,
    SUPER,
    FIRE_FLOWER,
    MINI_MUSHROOM,
    PROPELLER_SHROOM,
    PENGUIN_SUIT,
    ICE_FLOWER,
    MODE_COUNT
};

static const Type_e scTypeBaseTable[TYPE_COUNT] = {
    MARIO,
    LUIGI,
    BLUE_TOAD,
    YELLOW_TOAD
};

} // namespace daPyLabel
