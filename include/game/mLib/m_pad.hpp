#pragma once

#include <lib/egg/core/eggController.h>

namespace mPad {

enum CH_e {
    MPAD_CH_0,
    MPAD_CH_1,
    MPAD_CH_2,
    MPAD_CH_3,
    MPAD_CH_COUNT
};

void create();
void beginPad();
void endPad();

extern EGG::CoreController *g_currentCore;
extern EGG::CoreController *g_core[MPAD_CH_COUNT];

} // namespace mPad
