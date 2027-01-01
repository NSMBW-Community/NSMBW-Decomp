#pragma once
#include <game/SMachine/m_vec.hpp>

class dEffActorMng_c {
public:
    void createWaterSplashEff(mVec3_c &, u32, s8, mVec3_c);

    static dEffActorMng_c *m_instance;
};
