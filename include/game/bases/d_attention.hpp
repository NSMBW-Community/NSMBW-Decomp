#pragma once
#include <game/bases/d_actor.hpp>
#include <game/framework/f_base.hpp>
#include <game/mLib/m_vec.hpp>

class dAttention_c {
public:
    dAttention_c();
    ~dAttention_c();

    void entry(fBaseID_e id);
    fBase_c *search(mVec3_c pos);
    fBase_c *searchPlayer(const dActor_c *player, mVec3_c pos);

    u8 mPad[0x58];

    static dAttention_c *mspInstance;
};
