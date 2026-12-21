#pragma once
#include <game/SMachine/m_vec.hpp>

class dActor_c;
class dBc_c;

/// @brief The sides of a collider, named after the part of the actor that touches the controller.
/// @unofficial
enum BcLinkSide_e {
    BC_SIDE_FOOT, ///< The bottom of the actor touches the top of the controller.
    BC_SIDE_HEAD, ///< The top of the actor touches the bottom of the controller.
    BC_SIDE_WALL, ///< The actor touches the side of the controller.
    BC_SIDE_COUNT
};

class dBg_ctr_c {
public:
    typedef void CallbackF(dActor_c *self, dActor_c *other);
    typedef void CallbackH(dActor_c *self, dActor_c *other);
    typedef void CallbackW(dActor_c *self, dActor_c *other, u8);
    typedef bool CheckRevF(dActor_c *self, dActor_c *other);
    typedef bool CheckRevH(dActor_c *self, dActor_c *other);
    typedef bool CheckRevW(dActor_c *self, dActor_c *other, u8);

    dBg_ctr_c();
    ~dBg_ctr_c();

    void entry();
    void release();
    void set(dActor_c *, float, float, float, float, CallbackF *, CallbackH *, CallbackW *, u8, u8, mVec3_c *);
    void setOfs(float, float, float, float, mVec3_c *);
    void setOfsX1(float x);
    void setOfsX2(float x);
    void setOfsY1(float y);
    void setOfsY2(float y);
    void setAngleY3(short *);
    void calc();

    void addDokanMoveDiff(mVec3_c *);

    bool checkPointInRotObjBg(mVec3_c &, float);
    bool fn_80080880(float, float, float); ///< @unofficial
    bool checkLineInRotObjBg(nw4r::math::SEGMENT3 &, short *, int);
    void setLinkWallSlidPlayer(dBc_c *bc);
    void setLinkNetPlayer(dBc_c *bc);
    bool fn_80080e40(dBc_c *bc, u32, u8); ///< @unofficial
    bool checkRevisionState(u32);

    bool upperRevCheck(dActor_c *actor);
    bool underRevCheck(dActor_c *actor);
    bool sideRevCheck(dActor_c *actor, u8 dir);

    bool isType0() { return mType == 0; }
    bool isType1() { return mType == 1; }
    bool isType2() { return mType == 2; }

    float getLeft() { return m_60[0].x; }
    float getTop() { return m_60[0].y; }
    float getRight() { return m_60[2].x; }
    float getBottom() { return m_60[2].y; }
    float getRadius() { return mRadius; }

    dActor_c *mpActor;
    dBg_ctr_c *mpNext;
    dBg_ctr_c *mpPrev;
    dBc_c *mpLinkFirst[BC_SIDE_COUNT]; ///< Start of the list of colliders touching this controller.
    u8 mPad2[0x20];
    dActor_c *mpCarryActor;
    u8 mPad3[0x4];
    CallbackF *mpCallbackFoot;
    CallbackH *mpCallbackHead;
    CallbackW *mpCallbackWall;
    CheckRevF *mpCheckRevFoot;
    CheckRevH *mpCheckRevHead;
    CheckRevW *mpCheckRevWall;
    mVec2_c m_58;
    mVec2_c m_60[4];
    mVec2_c m_80;
    mVec2_c m_88;
    float mRadius;
    mVec3_c m_94;
    mVec2_c m_a0;
    mVec2_c m_ac;
    u8 mPad4[0xc];
    short *mRotation;
    short m_c0;
    short m_c2;
    u8 mPad5[0x4];
    int m_c8;
    int mType;
    int mFlags;
    int m_d4;
    u32 m_d8;
    bool mIsActive;
    u8 mAmiLine;
    u8 mLayer;
    int m_e0;

    static dBg_ctr_c *mEntryN;
};
