#pragma once

#include <game/SMachine/m_vec.hpp>

class daBossDemo_c;

class dActorMng_c {
public:
    u8 mPad1[0x18];
    daBossDemo_c *mpCurrBossDemo;
    u8 mPad2[0xc];
    int mGoombaZOrderThing;
    u8 mPad3[4];
    u32 mStartVolcanoEruptions;
    u8 mPad4[0x210];

    void createUpCoin(const mVec3_c &pos, u8 dir, u8 count, u8 layer);
    void allEnemyDeath(int);

    static dActorMng_c *m_instance;
};
