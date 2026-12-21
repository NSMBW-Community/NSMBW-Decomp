#pragma once

#include <game/common/d_bg_ctr.hpp>
#include <game/common/d_rc.hpp>

/// @unofficial
enum SensorFlags {
    SENSOR_IS_ONE = 0,
    SENSOR_IS_MANY = 1,
    SENSOR_TYPE_MASK = BIT_FLAG(0),
};

struct sBcOne {
    u32 mFlags;
    s32 mX, mY;
};

class sBcMany {
public:
    u32 mFlags;
    s32 mInfMargin;
    s32 mSupMargin;
    s32 mOffset;
};

/// @unofficial
class sBcPlayerPointData {
public:
    sBcMany mFoot;
    sBcMany mHead;
    sBcMany mWall;
    sBcMany mVine;
};

class dBc_c {
public:
    /// @unofficial
    enum Flag_e {
        FLAG_NONE = 0,
        FLAG_0 = BIT_FLAG(0),
        FLAG_1 = BIT_FLAG(1),
        FLAG_2 = BIT_FLAG(2),
        FLAG_3 = BIT_FLAG(3),
        FLAG_4 = BIT_FLAG(4),
        FLAG_5 = BIT_FLAG(5),
        FLAG_6 = BIT_FLAG(6),
        FLAG_7 = BIT_FLAG(7),
        FLAG_8 = BIT_FLAG(8),
        FLAG_9 = BIT_FLAG(9),
        FLAG_10 = BIT_FLAG(10),
        FLAG_11 = BIT_FLAG(11),
        FLAG_12 = BIT_FLAG(12),
        FLAG_13 = BIT_FLAG(13),
        FLAG_14 = BIT_FLAG(14),
        FLAG_15 = BIT_FLAG(15),
        FLAG_16 = BIT_FLAG(16),
        FLAG_17 = BIT_FLAG(17),
        FLAG_18 = BIT_FLAG(18),
        FLAG_19 = BIT_FLAG(19),
        FLAG_20 = BIT_FLAG(20),
        FLAG_21 = BIT_FLAG(21),
        FLAG_22 = BIT_FLAG(22),
        FLAG_23 = BIT_FLAG(23),
        FLAG_24 = BIT_FLAG(24),
        FLAG_25 = BIT_FLAG(25),
        FLAG_26 = BIT_FLAG(26),
        FLAG_27 = BIT_FLAG(27),
        FLAG_28 = BIT_FLAG(28),
        FLAG_29 = BIT_FLAG(29),
        FLAG_30 = BIT_FLAG(30),
        FLAG_31 = BIT_FLAG(31),

        // clang-format off
        FLAG_WALL_R =
            FLAG_0 | FLAG_2 | FLAG_4,
        FLAG_WALL_L =
            FLAG_1 | FLAG_3 | FLAG_5,
        FLAG_FOOT =
            FLAG_13 | FLAG_14 | FLAG_15 | FLAG_16 | FLAG_14 |
            FLAG_15 | FLAG_16 | FLAG_17 | FLAG_18 | FLAG_19 |
            FLAG_20,
        FLAG_HEAD =
            FLAG_26 | FLAG_27 | FLAG_28 | FLAG_29
        // clang-format on
    };

    /// @unofficial
    enum WATER_TYPE_e {
        WATER_CHECK_NONE,
        WATER_CHECK_WATER,
        WATER_CHECK_WATER_BUBBLE,
        WATER_CHECK_YOGAN,
        WATER_CHECK_POISON
    };

    /// @unofficial
    enum SakaType_e {
        SAKA_NONE = 10
    };

    typedef void (dBc_c::*AttrFunc)();

    typedef u32 (dBc_c::*checkObjFootFunc)(u32 flags, float);
    typedef u32 (dBc_c::*checkObjHeadFunc)(u32 flags, float);
    typedef u32 (dBc_c::*checkObjWallFunc)(u32 flags, int dir, float);

    dBc_c();
    virtual ~dBc_c();

    void init();
    void set(dActor_c *owner, const void *sensorFoot, const void *sensorHead, const void *sensorWall);
    void clear();
    void clearDamage();

    static bool isBGCoin(u32);
    bool getBGCoin(u32 flags, u32 p2, u32 p3, mVec3_c *pos, int p5);

    bool _checkBreakUnit(u32 p1, u8 p2, float x, float y);
    static bool checkBreakUnit(u32 p1, u8 p2, float x, float y, u8 layer, s8 plrNo, u8 actorKind);
    bool setHatenaBlockHit(u32 p1, u8 p2, float x, float y);
    u32 setBreakBlockHit(u32 p1, u8 p2, float x, float y);

    u8 getActorKind();

    bool setBgDamageFlag(int, float, float);
    void checkLink();
    u32 checkRide();
    u32 checkRidePlayer(dActor_c *player, u32 flags);
    bool checkRideAgain(dActor_c *player, u32 flags);

    u32 checkFoot();
    u32 checkFootEnm();
    u32 _checkFootOne(sBcOne *, u32);
    u32 _checkFootMany(sBcMany *, u32);
    u32 _checkObjFoot(u32 flags, float loopOffsX);
    u32 _checkObjFootLoop(u32, float);
    bool checkFootHitObjBg(dBg_ctr_c *ctr, float loopOffsX, mVec3_c footLine, mVec3_c *ret);
    u32 _checkFoot(float x, float y, u32 sensorFlags);
    u32 _checkFootBlock(float x, float y, u32 sensorFlags);
    int _checkFootSakaType(float x, float y, u32 *type, u32 *kind);
    u32 _checkFootSaka(u32 sensorFlags);
    u32 _checkSakaFly(u32 subkind, u32 sensorFlags);
    bool _checkFootAttr(u32);
    bool _checkFootAttr2(u32);
    u16 getFootAttr();

    /// @brief Gets the foot sensor line relative to the owner.
    /// @details The vector is not a proper vector, but rather [left X, right X, Y].
    bool getFootOfs(mVec3_c *ofs);

    u32 checkHead(unsigned long);
    u32 _checkHeadOne(sBcOne *, u32);
    u32 _checkHeadMany(sBcMany *, u32);
    u32 _checkObjHead(u32 flags, float loopOffsX);
    u32 _checkObjHeadLoop(u32, float);
    bool checkHeadHitObjBg(dBg_ctr_c *ctr, float loopOffsX, mVec3_c &headLine, mVec3_c *ret);
    u32 _checkHead(float x, float y, u32 sensorFlags);
    u32 _checkHeadBlock(float x, float y, u32 sensorFlags);
    void _checkHeadRev(u32, float y, u32 sensorFlags);
    u32 _checkHeadSaka(u32 sensorFlags);
    void _checkHeadAttr(u32);
    u16 getHeadAttr();

    /// @brief Gets the head sensor line relative to the owner.
    /// @details The vector is not a proper vector, but rather [left X, right X, Y].
    bool getHeadOfs(mVec3_c *ofs);

    u32 checkWall(float *);
    u32 checkWallEnm(float *);
    u32 checkWallCommon(int, int);
    u32 _checkWallOne(sBcOne *, int dir, u32);
    u32 _checkWallMany(sBcMany *, int dir, u32);
    u32 _checkObjWall(u32 flags, int dir, float loopOffsX);
    u32 _checkObjWallLoop(u32, int dir, float);
    int checkWallHitObjBg(dBg_ctr_c *ctr, int dir, float loopOffsX, mVec3_c wallLine, mVec3_c *ret);
    bool _checkCancelWall(float x, float y);
    u32 _checkWall(float x, float y, u32 sensorFlags, int dir);
    void _checkWallAttr(u32, int);
    u16 getWallAttr(int);
    void setWallSlidObjBg(dBg_ctr_c *, const mVec3_c &);

    /// @brief Gets the wall sensor line relative to the owner.
    /// @details The vector is not a proper vector, but rather [X, bottom Y, top Y].
    bool getWallOfs(mVec3_c *ofs, int dir);

    bool checkPole(sBcMany *);
    u32 checkVine(sBcMany *);

    bool checkObjBgWallVsPlayer(nw4r::math::SEGMENT3 &segment);
    bool checkObjBgRoofVsPlayer(nw4r::math::SEGMENT3 &segment);

    bool hasSensorFoot() { return mpSensorFoot != nullptr; }
    bool hasSensorHead() { return mpSensorHead != nullptr; }
    bool hasSensorWall() { return mpSensorWall != nullptr; }

    bool checkRoofPlayer(const mVec3_c *, float *);
    bool checkDokanDown(mVec3_c *, int *);
    bool checkDokanUp(mVec3_c *, int *);
    bool checkDokanLR(mVec3_c *, u8, int *, float, float);
    void setRideOnObjBg(dBg_ctr_c *, const mVec3_c &);
    bool getObjBgCoin(dBg_ctr_c *, mVec3_c *, u32);
    bool checkWallPlayer(const mVec3_c *, const mVec3_c *, float *);

    void checkBombBreak(mVec2_c, mVec2_c);

    s8 getPlrNo(float y);
    dActor_c *getActor(float y);
    u32 checkBgPlr(dActor_c *);
    u32 checkBgMameBlockPlr(u8 dir);
    u32 checkBgPlrUD(dActor_c *);
    u32 checkBgPlrLR(dActor_c *);
    void clearBgcSaveAll();
    bool setLinkW(dBg_ctr_c *bgCtr, dBc_c *bc);
    dBc_c *getLinkW(dBg_ctr_c *bgCtr);
    bool setWakuCoinAppear(u32 p1, u32 p2, u32 p3, mVec3_c *pos);
    bool setFootAttr(u8 attr);

    int getSakaType();
    u32 getSakaDir();
    u32 getSakaUpDown(u8 dir);
    u32 getSakaUpDown(u8 dir, u32 subkind);
    s16 getSakaAngle(u8 dir);
    s16 getSakaAngleBySpeed(float);
    s16 getSakaMoveAngle(u8 dir);
    s16 getHeadSakaAngle(u8 dir);
    s16 getHeadSakaMoveAngle(u8 dir);

    void _attrNormal();
    void _attrNuma();
    void _attrLeft();
    void _attrRight();

    static void setObjBgCheckFunc(int loopType);
    static bool _isDifferentPos(float x, float y);
    static int checkWaterDepth(float, float, u8, u8, float *);
    static WATER_TYPE_e checkWater(float, float, u8, float *);
    static WATER_TYPE_e checkWaterFace(float, float, u8, float *);
    static bool getAirWaterHitPos(mVec2_c *);
    static bool getAirWaterHitAngle(short *);
    static bool checkManyPoint(float *, float);
    static bool checkBg(float x, float y, u8 layer, u8, u32 flags);
    static bool checkObjBg(float x, float y, u8, u8 layer);
    static bool checkWireNet(float x, float y, unsigned char layer);

    static bool checkGround(const mVec3_c *, float *, u8, u8, s8);
    static bool checkGround(const mVec3_c *, float *, int *, u8, u8, s8);
    static bool checkGroundAngle(const mVec3_c *, float *, s16 *, u8, u8, s8, int *, int);
    static bool checkGroundHalf(const mVec3_c *, float *, u8, u8);

    static dActor_c *checkObjBgVsLine(nw4r::math::SEGMENT3 &, short *, u8, u8);

    static bool checkTenjou(const mVec3_c *, float *, u8, u8);
    static BOOL checkWall(const mVec3_c *, const mVec3_c *, float *, u8, u8, dActor_c **);
    static int checkHitMameBlock(float x, float y, u8 layer);
    static bool checkBgMameBlock(float x, float y, u8 layer);
    static u32 getUnitType(float x, float y, u8 layer);
    static u32 getUnitKind(float x, float y, u8 layer);
    static u32 _getUnitType(u16 x, u16 y, u8 layer);
    static u32 _getUnitKind(u16 x, u16 y, u8 layer);

    u32 getFlags() const { return mFlags; }
    float get_4c() const { return m_4c; }

    int getRidePlrNo() const { return mRidePlrNo; }
    int getOwningPlrNo() const { return mOwningPlrNo; }

    u32 isWallR() { return mFlags & FLAG_WALL_R; }
    u32 isWallL() { return mFlags & FLAG_WALL_L; }
    u32 isWall() { return mFlags & (FLAG_WALL_R | FLAG_WALL_L); }
    u32 isWall(u8 dir) { return mFlags & (FLAG_WALL_R << dir); }
    bool isFoot(); // { return mFlags & FLAG_FOOT; }
    u32 isHead() { return mFlags & FLAG_HEAD; }
    u32 isCollision() { return mFlags & (FLAG_WALL_L | FLAG_WALL_R | FLAG_FOOT | FLAG_HEAD); }

    static void setCheckObjFootFunc(checkObjFootFunc func) { checkObjFoot = func; }
    static void setCheckObjHeadFunc(checkObjHeadFunc func) { checkObjHead = func; }
    static void setCheckObjWallFunc(checkObjWallFunc func) { checkObjWall = func; }

    static int getSensorFlags(const void *sensor) { return *(int *) sensor; }
    static int getSensorType(u32 flags) { return flags & SENSOR_TYPE_MASK; }

    static int toTile(float v) { return (u16) v & ~0xf; }
    static int toTile(int v) { return v & ~0xf; }
    static int toQuarterTile(float v) { return (u16) v & ~0x7; }

    static int toQuarterTileIdx(float v) {
        s16 pos = v;
        return pos >> 3;
    }
    static int toTileIdx(float v) {
        s16 pos = v;
        return pos >> 4;
    }

    dActor_c *mpOwner;
    const void *mpSensorFoot; ///< The foot sensor (@ref sBcOne or @ref sBcMany, see @ref SensorFlags).
    const void *mpSensorHead; ///< The head sensor (@ref sBcOne or @ref sBcMany, see @ref SensorFlags).
    const void *mpSensorWall; ///< The wall sensor (@ref sBcOne or @ref sBcMany, see @ref SensorFlags).
    mVec3_c *mpOwnerPos;
    mVec3_c *mpOwnerLastPos;
    mVec3_c *mpOwnerSpeed;
    mVec3_c mPushForce;
    mVec2_c mOwnerPosDelta;
    mVec2_c m_34;
    mVec2_c m_3c;
    float m_44;
    float m_48;
    float m_4c;
    dRc_c *mpRc;
    dActor_c *mpNoHitActor;
    dBg_ctr_c *mpBgcSave[BC_SIDE_COUNT];
    dBg_ctr_c *mpBgcSaveLR[2];
    dBc_c *mpLinkNext[BC_SIDE_COUNT]; ///< The next collider in dBg_ctr_c's @ref dBg_ctr_c::mpLinkFirst "linked list".
    dBc_c *mpLinkNextW[2]; ///< The next collider in dBg_ctr_c's @ref dBg_ctr_c::mpLinkFirst "linked list" for walls.
    dBg_ctr_c *mpLinkBgcW[2]; ///< The dBg_ctr_c for each slot in #mpLinkNextW.
    u32 mFlags;
    u32 mPrevFlags;
    u32 mLastUnitType;
    u32 mLastUnitKind;
    s8 mOwningPlrNo;
    s8 mRidePlrNo;
    u16 mLastX;
    u16 mLastY;

    u32 mFootAttr;
    u8 mFootUnitType;
    u8 mFootPrevUnitType;

    u32 mHeadAttr;
    u8 mHeadUnitType;
    u8 mHeadPrevUnitType;

    u32 mWallAttr[2];
    u8 mWallUnitType[2];
    u8 mWallPrevUnitType[2];

    u8 mPlayerFlags;

    u8 mSlopeType;
    s16 mSlopeAngle;
    u8 mFlippedSlopeType;
    s16 mFlippedSlopeAngle;

    int m_c4;
    mAng mAdjacentSlopeAngle;
    int mFenceType;
    dBg_ctr_c *mpFenceCollision;
    float mFenceY;
    float mIceSpeedParam;
    float mIceSpeed;
    u8 m_e0;
    s8 m_e1;
    u8 m_e2;
    u8 mDirection;
    bool mGrounded;
    u8 mAmiLine;
    u8 *mpLayer;
    u8 mLayer;
    bool mRelatedDokan;

    static u16 gUnitX;
    static u16 gUnitY;
    static checkObjFootFunc checkObjFoot;
    static checkObjHeadFunc checkObjHead;
    static checkObjWallFunc checkObjWall;
    static WATER_TYPE_e gWaterType;
    static mVec2_c gWaterPos;
    static s16 gWaterAngle;
};
