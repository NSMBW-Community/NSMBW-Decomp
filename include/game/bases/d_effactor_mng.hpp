#pragma once
#include <game/cLib/c_line.hpp>
#include <game/mLib/m_vec.hpp>

class dEffActorMng_c {
public:
    bool createWaterSplashEff(mVec3_c &, u32, s8, mVec3_c);
    bool createBlockFragEff(mVec3_c &, u32, s8);

    u32 eff_set(void *, mVec3_c &, u32, s8);

    u16 mActiveEffects;

    static dEffActorMng_c *m_instance;
    static cLineMg_c ms_linkManager;
};
