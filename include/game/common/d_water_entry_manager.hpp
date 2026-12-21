#pragma once

#include <game/SMachine/m_vec.hpp>

class dWaterEntryMng_c {
public:
    u8 mPad[0x8c0];
    float m_8c0;

    float get_8c0() const { return m_8c0; }

    s8 WaterAriaCheck(mVec2_c *, mVec2_c *, float *, short *, u8);

    static dWaterEntryMng_c *m_instance;
};
