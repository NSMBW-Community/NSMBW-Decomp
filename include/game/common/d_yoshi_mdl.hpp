#pragma once

#include <game/common/d_player_model_base.hpp>

class dYoshiMdl_c : public dPyMdlBase_c {
public:
    enum YoshiColor_e {};

    dYoshiMdl_c(u8 modelType);

    YoshiColor_e getColor() { return mColor; }

    u8 mPad[0x40];
    YoshiColor_e mColor;
    u8 mPad2[0x1b4];
};
