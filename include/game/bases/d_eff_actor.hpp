#pragma once
#include <game/bases/d_effactor_mng.hpp>

class dEffActor_c {
public:
    dEffActor_c() : mpSelf(this) {
        mDeleteRequested = FALSE;
        dEffActorMng_c::ms_linkManager.addLastLineNode(&mNode);
    }

    virtual ~dEffActor_c() {
        dEffActorMng_c::ms_linkManager.removeLineNode(&mNode);
    }

    virtual void create();
    virtual void execute();
    virtual void draw();
    virtual void doDelete();

    void calcSpeedY();
    void posMove(mVec3_c);

    mVec3_c mPos;
    mVec3_c mSpeed;
    mVec3_c mSpeedMax;
    mVec3_c mScale;
    mAng3_c mAngle;
    float mAccelY;
    u8 mPad1[0x4];
    u32 mParam;
    u16 mDecayTimer;
    u8 mPad2[0x4];
    BOOL mDeleteRequested;
    cLineNd_c mNode;
    void *mpSelf;
};
