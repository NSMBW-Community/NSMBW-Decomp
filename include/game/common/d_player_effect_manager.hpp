#pragma once

#include <game/SMachine/m_vec.hpp>

class dPyEffect_c {
public:
    enum Type_e {
        TYPE_WATER_OUT_NORMAL,
        TYPE_WATER_OUT_MINI,
        TYPE_WATER_IN_NORMAL,
        TYPE_WATER_IN_MINI,
        TYPE_SMALL_SPLASH
    };
};

class dPyEffectMng_c {
public:
    dPyEffectMng_c();
    ~dPyEffectMng_c();

    void update();
    void setEffect(dPyEffect_c::Type_e type, mVec3_c &, float, u8 layer);

    u8 mPad[0xc5c];

    static dPyEffectMng_c *mspInstance;
};
