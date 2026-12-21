#include <game/bases/d_bc.hpp>
#include <game/bases/d_bg.hpp>
#include <game/bases/d_actor.hpp>
#include <game/bases/d_a_player_manager.hpp>
#include <game/bases/d_block_manager.hpp>
#include <game/bases/d_bg_parameter.hpp>
#include <game/bases/d_effectmanager.hpp>
#include <game/bases/d_next.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/bases/d_water_entry_manager.hpp>
#include <constants/sound_list.h>

const float l_saka_data[][2] = {
    { 16.0f, -1.0f },
    { 0.0f, 1.0f },
    { 16.0f, -0.5f },
    { 8.0f, -0.5f },
    { 0.0f, 0.5f },
    { 8.0f, 0.5f },
    { 16.0f, -2.0f },
    { 32.0f, -2.0f },
    { -16.0f, 2.0f },
    { 0.0f, 2.0f },
    { 0.0f, 0.0f },
    { 16.0f, -0.25f },
    { 12.0f, -0.25f },
    { 8.0f, -0.25f },
    { 4.0f, -0.25f },
    { 0.0f, 0.25f },
    { 4.0f, 0.25f },
    { 8.0f, 0.25f },
    { 12.0f, 0.25f }
};

const float l_head_saka_data[][2] = {
    { 0.0f, 1.0f },
    { 16.0f, -1.0f },
    { 0.0f, 0.5f },
    { 8.0f, 0.5f },
    { 16.0f, -0.5f },
    { 8.0f, -0.5f },
    { 0.0f, 2.0f },
    { -16.0f, 2.0f },
    { 32.0f, -2.0f },
    { 16.0f, -2.0f },
    { 16.0f, 0.0f },
    { 0.0f, 0.25f },
    { 4.0f, 0.25f },
    { 8.0f, 0.25f },
    { 12.0f, 0.25f },
    { 16.0f, -0.25f },
    { 12.0f, -0.25f },
    { 8.0f, -0.25f },
    { 4.0f, -0.25f }
};

const u8 l_saka_type[] = {
    3, 3,
    2, 2, 2, 2,
    4, 4, 4, 4,
    0,
    1, 1, 1, 1,
    1, 1, 1, 1
};

const u8 l_saka_dir[] = {
    DIR_LR_L, DIR_LR_R,
    DIR_LR_L, DIR_LR_L,
    DIR_LR_R, DIR_LR_R,
    DIR_LR_L, DIR_LR_L,
    DIR_LR_R, DIR_LR_R,
    DIR_LR_R,
    DIR_LR_L, DIR_LR_L,
    DIR_LR_L, DIR_LR_L,
    DIR_LR_R, DIR_LR_R,
    DIR_LR_R, DIR_LR_R
};

const s16 l_saka_angle[] = {
    DEG_TO_ANGLE(45), -DEG_TO_ANGLE(45), // 1/1 slope
    DEG_TO_ANGLE(26.6), DEG_TO_ANGLE(26.6), // 1/2 slope
    -DEG_TO_ANGLE(26.6), -DEG_TO_ANGLE(26.6), // 1/2 slope
    DEG_TO_ANGLE(63.404), DEG_TO_ANGLE(63.404), // 2/1 slope
    -DEG_TO_ANGLE(63.404), -DEG_TO_ANGLE(63.404), // 2/1 slope
    0, // no slope
    DEG_TO_ANGLE(14.036), DEG_TO_ANGLE(14.036), // 1/4 slope
    DEG_TO_ANGLE(14.036), DEG_TO_ANGLE(14.036), // 1/4 slope
    -DEG_TO_ANGLE(14.036), -DEG_TO_ANGLE(14.036), // 1/4 slope
    -DEG_TO_ANGLE(14.036), -DEG_TO_ANGLE(14.036), // 1/4 slope

};

const s16 l_head_saka_angle[] = {
    -DEG_TO_ANGLE(45), DEG_TO_ANGLE(45), // 1/1 slope
    -DEG_TO_ANGLE(26.6), -DEG_TO_ANGLE(26.6), // 1/2 slope
    DEG_TO_ANGLE(26.6), DEG_TO_ANGLE(26.6), // 1/2 slope
    -DEG_TO_ANGLE(63.404), -DEG_TO_ANGLE(63.404), // 2/1 slope
    DEG_TO_ANGLE(63.404), DEG_TO_ANGLE(63.404), // 2/1 slope
    0, // no slope
    -DEG_TO_ANGLE(14.036), -DEG_TO_ANGLE(14.036), // 1/4 slope
    -DEG_TO_ANGLE(14.036), -DEG_TO_ANGLE(14.036), // 1/4 slope
    DEG_TO_ANGLE(14.036), DEG_TO_ANGLE(14.036), // 1/4 slope
    DEG_TO_ANGLE(14.036), DEG_TO_ANGLE(14.036), // 1/4 slope
};

const int l_attrTable[] = {
    2, 1, 1, 1, 0,
    0, 0, 1, 1, 0,
    1, 1, 1, 1,
    1, 1, 3, 0
};

dBc_c::checkObjFootFunc dBc_c::checkObjFoot;
dBc_c::checkObjHeadFunc dBc_c::checkObjHead;
dBc_c::checkObjWallFunc dBc_c::checkObjWall;

u16 dBc_c::gUnitX;
u16 dBc_c::gUnitY;
dBc_c::WATER_TYPE_e dBc_c::gWaterType;
mVec2_c dBc_c::gWaterPos;
s16 dBc_c::gWaterAngle;

dBc_c::dBc_c() {
    init();
    mpRc = nullptr;
    mAmiLine = 1;
    mLayer = 0;
    mpLayer = &mLayer;
}

dBc_c::~dBc_c() {}

void dBc_c::init() {
    mpSensorFoot = nullptr;
    mpSensorHead = nullptr;
    mpSensorWall = nullptr;
    mOwningPlrNo = -1;
    mRidePlrNo = -1;
    clear();
}

void dBc_c::clear() {
    mFlags = 0;
    mSlopeType = SAKA_NONE;
    mSlopeAngle = l_saka_angle[mSlopeType];
    mFlippedSlopeType = SAKA_NONE;
    mFlippedSlopeAngle = l_head_saka_angle[mFlippedSlopeType];
    mAdjacentSlopeAngle = 0;
    m_e2 = 2;

    mFootUnitType = 0;
    mHeadUnitType = 0;
    mWallUnitType[0] = 0;
    mWallUnitType[1] = 0;

    clearDamage();
    mPushForce.set(0.0f, 0.0f, 0.0f);
}

void dBc_c::set(dActor_c *owner, const void *sensorFoot, const void *sensorHead, const void *sensorWall) {
    mpOwner = owner;
    mpSensorFoot = sensorFoot;
    mpSensorHead = sensorHead;
    mpSensorWall = sensorWall;
    mpLayer = &mLayer;
    if (owner != nullptr) {
        mpOwnerPos = &owner->mPos;
        mpOwnerLastPos = &owner->mLastPos;
        mpOwnerSpeed = &owner->mSpeed;
        mOwningPlrNo = owner->getPlrNo();
        mpLayer = &owner->mLayer;
    }
}

bool dBc_c::checkManyPoint(float *p, float f) {
    if (*p >= f) {
        return true;
    }
    *p += 8.0f;
    if (*p > f) {
        *p = f;
    }
    return false;
}

bool dBc_c::isBGCoin(ulong flags) {
    return (flags >> 1) & 1;
}

bool dBc_c::getBGCoin(ulong flags, ulong p2, ulong p3, mVec3_c *pos, int p5) {
    s8 plrNo = getPlrNo(pos->y);
    if (plrNo == -1) {
        return false;
    }
    if (isBGCoin(flags)) {
        if (p3 & 0x40000) {
            if ((p2 & 0xff) == 2) {
                return true;
            }
            mVec3_c tmp = *pos;
            daPyMng_c::incCoin(plrNo);
            daPyMng_c::addScore(100, plrNo);
            if ((p2 & 0xff) == 4) {
                EffectManager_c::SetBlueCoinEffect(&tmp);
            } else {
                EffectManager_c::SetCoinEffect(&tmp);
            }
            mVec3_c p((s16) toTile(pos->x) + 8.0f, (s16) toTile(pos->y) - 8.0f, 0.0f);
            dAudio::SoundEffectID_t(SE_OBJ_GET_COIN).playMapSound(p, dAudio::getRemotePlayer(plrNo));

            if (p5) {
                int x = toTile(pos->x);
                int y = toTile(-pos->y);
                dBg_c::m_bg_p->BgUnitChange(x, y, mLayer, 0);
            }
            return true;
        }
        if (p3 & 0x20000) {
            if ((p2 & 0xff) == 2) {
                return true;
            }
            dBlockMng_c::BlockInfo_t info;
            info.mX = toTile(pos->x);
            info.mY = toTile(-pos->y);
            info.m_08 = p2 & 0xff;
            info.m_09 = plrNo;
            dBlockMng_c::m_instance->fn_80088b30(info);
            return true;
        }
    }
    return false;
}

bool dBc_c::setWakuCoinAppear(ulong p1, ulong p2, ulong p3, mVec3_c *pos) {
    if (p1 == false) {
        u8 a = p2 & 0xff;
        if ((a == 40 || a == 41 || a == 42) && p3 & 0x80000) {
            u16 x = toTile(pos->x);
            u16 y = toTile(-pos->y);
            dBg_c::m_bg_p->EntryWakuCoin(a, x, y, mLayer);
            return true;
        }
    }
    return false;
}

void dBc_c::clearDamage() {
    m_e1 = -1;
    m_e0 = 0;
}

bool dBc_c::setBgDamageFlag(int kind, float x, float y) {
    u32 t = dBc_c::getUnitType(x, y, mLayer);
    u32 a = (u8) dBc_c::getUnitKind(x, y, mLayer);
    bool smth = false;
    if (t & 0x1000) {
        if (a < 3) {
            if (a == kind && (a == 2 || a == 3 || a == 1 && mOwnerPosDelta.x < 0.0f || a == 0 && mOwnerPosDelta.x > 0.0f)) {
                smth = true;
            }
        } else if (a == 4 || a == 5 || a == 6) {
            s16 tileX = toTile(x);
            float tx = tileX + 8.0f;
            float tmpx = x - mpOwnerPos->x;
            float ty = std::fmodf(-y, 16.0f);
            float shift = 0.0f;
            switch (a) {
                case 4:
                    shift = (16.0f - ty) / 4.0f;
                    break;
                case 5:
                    shift = (16.0f - ty) / 8.0f + 2.0f;
                    break;
                case 6:
                    shift = (16.0f - ty) / 8.0f;
                    break;
                default:
                    break;
            }
            if (nw4r::math::FAbs(tx - mpOwnerPos->x) < nw4r::math::FAbs(tmpx) + shift - 1.0f) {
                if (tmpx < 0.0f) {
                    if (mpOwnerPos->x >= tx - shift) {
                        smth = true;
                    }
                } else {
                    if (mpOwnerPos->x <= tx + shift) {
                        smth = true;
                    }
                }
            }
        } else {
            smth = true;
        }
    }
    if (smth) {
        m_e0 |= 1 << kind;
        if (m_e1 < a) {
            m_e1 = a;
        }
        return true;
    } else {
        static const u32 someFlags[] = { 0x819, 0x819, 0x8899, 0x4899 };
        if (t & someFlags[kind]) {
            m_e0 |= 0x80;
        }
        return false;
    }
}

bool dBc_c::_checkBreakUnit(ulong p1, u8 p2, float x, float y) {
    s8 plrNo = getPlrNo(y);
    return checkBreakUnit(p1, p2, x, y, mLayer, plrNo, getActorKind());
}

bool dBc_c::checkBreakUnit(ulong p1, u8 p2, float x, float y, u8 layer, s8 plrNo, u8 actorKind) {
    if (!(p1 & 0x4000)) {
        return false;
    }
    u32 type = getUnitType(x, y, layer);
    u32 kind = getUnitKind(x, y, layer);

    if (type == 0 || (type & 2) || (type & 0x2000)) {
        return false;
    }

    int v = -1;
    if (type & 0x10) {
        v = 1;
    }
    if (type & 4) {
        v = 0;
    }
    if (type & 8) {
        v = 2;
    }

    if (v == -1) {
        return false;
    }

    u16 tx = toTile(x);
    u16 ty = toTile(-y);
    dBlockMng_c::BlockInfo2_t info;
    info.mX = tx;
    info.mY = -ty;
    info.m_08 = kind;
    info.m_0c = v;
    info.m_10 = p2;
    info.m_11 = plrNo;
    info.m_12 = actorKind;
    dBlockMng_c::m_instance->fn_80088970(info);
    return true;
}

bool dBc_c::setHatenaBlockHit(ulong p1, u8 p2, float x, float y) {
    s8 plrNo = getPlrNo(y);
    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);

    if (type & 4) {
        if (p2 != 2 && (type & 0x2000)) {
            return false;
        }

        if (p1 & 0x100000) {
            dBlockMng_c::BlockInfo3_t info;
            info.mX = toTile(x);
            info.mY = -toTile(-y);
            info.mKind = kind;
            info.m_0c = p2;
            info.m_0d = 0;
            info.m_0e = plrNo;
            info.m_0f = getActorKind();
            dBlockMng_c::m_instance->fn_800883e0(info);
            return true;
        }
    }
    return false;
}

u32 dBc_c::setBreakBlockHit(ulong p1, u8 p2, float x, float y) {
    s8 plrNo = getPlrNo(y);
    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);

    static const u32 resStuff[] = { 0x200, 0x200, 0x80000000, 0x800000 };
    static const u32 resStuff2[] = { 0x100, 0x100, 0x40000000, 0x400000 };

    int tx = toTile(x);
    int ty = toTile(-y);

    u32 res = 0;
    if (type & 0x10) {
        if (p1 & 0x800000) {
            dBlockMng_c::BlockInfo3_t info;
            info.mX = tx;
            info.mY = -ty;
            info.mKind = kind;
            info.m_0c = p2;
            info.m_0d = 0;
            info.m_0e = plrNo;
            info.m_0f = getActorKind();
            if (dBlockMng_c::m_instance->fn_800883e0(info)) {
                res = resStuff[p2 & 0b11];
            } else {
                res = resStuff2[p2 & 0b11];
            }
        } else if (p1 & 0x400000) {
            dBlockMng_c::BlockInfo3_t info;
            info.mX = tx;
            info.mY = -ty;
            info.mKind = kind;
            info.m_0c = p2;
            info.m_0d = 1;
            info.m_0e = plrNo;
            info.m_0f = getActorKind();
            dBlockMng_c::m_instance->fn_800883e0(info);
            res = resStuff[p2 & 0b11];
        }
    }

    return res;
}

u32 dBc_c::checkFoot() {
    if (mpSensorFoot == nullptr) {
        return FLAG_NONE;
    }

    mFootPrevUnitType = mFootUnitType;
    mFootUnitType = 0x10;
    mFootAttr = 0;
    m_e0 &= ~BIT_FLAG(2);
    mLastUnitType = 0;
    mLastUnitKind = 0;
    mIceSpeed = 0.0f;
    mPlayerFlags &= ~BIT_FLAG(2);
    ulong sensorFlags = getSensorFlags(mpSensorFoot);
    u32 res = _checkFootSaka(sensorFlags);
    if (!(res & (FLAG_13 | FLAG_14))) {
        mSlopeType = SAKA_NONE;
        mSlopeAngle = l_saka_angle[mSlopeType];
        m_e2 = 2;
        switch (getSensorType(sensorFlags)) {
            case SENSOR_IS_ONE: {
                res = _checkFootOne((sBcOne *) mpSensorFoot, sensorFlags);
                break;
            }
            case SENSOR_IS_MANY:
                res = _checkFootMany((sBcMany *) mpSensorFoot, sensorFlags);
                break;
        }
    }

    if (!(sensorFlags & BIT_FLAG(2))) {
        u32 checkRes = (this->*checkObjFoot)(sensorFlags, 0.0f);
        if (checkRes != 0) {
            res &= 0xffe01fff;
            res |= checkRes;
        }
    }

    if (m_e0 & BIT_FLAG(7)) {
        m_e0 &= ~(BIT_FLAG(2) | BIT_FLAG(7));
    }

    if (res & FLAG_16) {
        if (mFootUnitType != 1 || (sensorFlags & BIT_FLAG(4))) {
            mIceSpeedParam = 1.0f;
        } else if (sensorFlags & BIT_FLAG(5)) {
            sLib::chase(&mIceSpeedParam, 1.0f, 0.03f);
        } else {
            sLib::chase(&mIceSpeedParam, 1.0f, 0.01f);
        }
    } else {
        mIceSpeedParam = 0.0f;
    }

    res &= 0x3ffe000;
    mFlags = (mFlags & 0xfc001fff) | res;
    mDirection = DIR_LR_R;
    if (mpOwnerSpeed->x < 0.0f) {
        mDirection = DIR_LR_L;
    }
    mPushForce.set(0.0f, 0.0f, 0.0f);

    static AttrFunc scAttrFunc[] = {
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNuma,
        &dBc_c::_attrRight,
        &dBc_c::_attrLeft,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal,
        &dBc_c::_attrNormal
    };

    (this->*(scAttrFunc[mFootUnitType]))();

    return res;
}

u32 dBc_c::_checkFootOne(sBcOne *sensor, ulong p) {
    mVec2_c v(sensor->mX / 4096.0f, sensor->mY / 4096.0f);
    u32 res = _checkFoot(v.x, v.y, p) & 0xff7fffff;
    gUnitX = gUnitY = 0xffff;
    u32 res2 = _checkFootBlock(v.x, v.y, p);
    return res | res2;
}

u32 dBc_c::_checkFootMany(sBcMany *sensor, ulong p) {
    u32 res = 0;
    float dist = sensor->mOffset / 4096.0f;
    float x, y;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        x = sensor->mInfMargin / 4096.0f;
        y = sensor->mSupMargin / 4096.0f;
    } else {
        x = sensor->mSupMargin / 4096.0f;
        y = sensor->mInfMargin / 4096.0f;
    }
    float currX = x;
    bool found = true;
    do {
        u32 tmpres = _checkFoot(currX, dist, p);
        if (!(tmpres & 0x1000000)) {
            found = false;
        }
        res |= tmpres;
    } while (!checkManyPoint(&currX, y));
    if (!found) {
        res &= 0xfeffffff;
    }
    gUnitX = gUnitY = 0xffff;
    if (res & 0x800000) {
        res &= 0xff7fffff;
        x -= 1.0f;
        y += 1.0f;
    }
    currX = x;
    do {
        res |= _checkFootBlock(currX, dist, p);
    } while (!checkManyPoint(&currX, y));
    return res;
}

u32 dBc_c::_checkFoot(float x, float y, ulong sensorFlags) {
    float footX = mpOwnerPos->x + x;
    float footY = mpOwnerPos->y + y;
    u32 type = getUnitType(footX, footY, mLayer);
    u32 kind = getUnitKind(footX, footY, mLayer);
    if (type == 0 && kind == 0) {
        return FLAG_NONE;
    }
    if (mLastUnitType == 0) {
        mLastUnitType = type;
        mLastUnitKind = kind;
    }
    mVec3_c pos(footX, footY, 0.0f);

    if (isBGCoin(type)) {
        getBGCoin(type, kind, sensorFlags, &pos, 1);
        return FLAG_NONE;
    }

    if (setWakuCoinAppear(type, kind, sensorFlags, &pos)) {
        return FLAG_NONE;
    }

    if (_checkBreakUnit(sensorFlags, 3, footX, footY)) {
        u32 res = FLAG_22;
        if (!(sensorFlags & BIT_FLAG(28))) {
            res |= FLAG_13;
        }
        return res;
    }

    if ((type & 4) && (type & 0x2000)) {
        return FLAG_NONE;
    }

    if (type & 0x20 && (kind & 0xff) == 10 && !(type & 0x8000)) {
        type = (type & ~BIT_FLAG(5)) | 1;
    }

    setBgDamageFlag(2, footX, footY);

    u32 res = 0;
    u32 mask = 0x8899;
    u32 mask2 = 0x8000;
    if (sensorFlags & mask2) {
        mask |= BIT_FLAG(19);
        mask2 |= BIT_FLAG(19);
    }
    if (type & mask) {
        if ((mask & mask2) && (type & 0x20)) {
            return FLAG_NONE;
        }
        if ((type & 0x400) && (sensorFlags & 0x2000)) {
            return FLAG_NONE;
        }

        if (type & 0x14) {
            res |= BIT_FLAG(23);
        }

        if ((type & 0x10000) && (type & 1)) {
            int k = kind & 0xff;
            if (k == 8 || k == 10 || k == 12) {
                res |= BIT_FLAG(24);
            }
        }

        bool smth;
        if (type & 0x10 && sensorFlags & 0x800000) {
            smth = true;
        } else {
            smth = false;
        }

        if (smth && sensorFlags & FLAG_28) {
            return FLAG_NONE;
        }

        bool hit = false;
        u32 uVar13 = 0b1111;
        switch (checkHitMameBlock(footX, footY, mLayer)) {
            case 0:
                uVar13 = 0b111;
                hit = true;
                break;
            case 2:
                uVar13 = 0b1111;
                hit = true;
                break;
        }
        if (type & mask2 && ((kind >> 16) & 0xff) != 3) {
            s16 ty = toTile(-footY);
            float tmp = -(mpOwnerLastPos->y + y);
            if (tmp > ty + 1.0f && !(mFlags & 0x200000 && mFlags & 0x4000 && mFlags & 0x20000000)) {
                hit = false;
            }
        }
        if (hit) {
            if (type & 0x2000000 && !mGrounded) {
                u16 newX = toTile(footX);
                u32 tileY = toTile((int) -footY);
                u16 newY = toTile(tileY - 0.1f);
                u32 type2 = _getUnitType(newX, newY, mLayer);
                u32 kind2 = _getUnitKind(newX, newY, mLayer);
                if (type2 & 0x20 && (kind2 & 0xff) != 10 && ((kind2 >> 16) & 0xff) != 10) {
                    return FLAG_NONE;
                }
            }
            if (type & mask2) {
                res |= FLAG_21;
            }
            if (_checkFootAttr2(kind) && !(sensorFlags & BIT_FLAG(31))) {
                int iy = -footY;
                u16 tmp = iy & ~uVar13;
                float shiftY = -(tmp - -footY);
                if (mOwnerPosDelta.y != 0.0f) {
                    float tmp = -(mOwnerPosDelta.y - 1.0f);
                    if (tmp < 2.0f) {
                        tmp = 2.0f;
                    }
                    if (shiftY > tmp) {
                        shiftY = tmp;
                    } else if (shiftY < 0.0f) {
                        shiftY = 0.0f;
                    }
                }
                mpOwnerPos->y += shiftY;
            }
            res |= 0x2000;
        }
    }

    return res;
}

u32 dBc_c::_checkFootBlock(float x, float y, ulong sensorFlags) {
    float footX = mpOwnerPos->x + x;
    float footY = mpOwnerPos->y + y;
    if (!_isDifferentPos(footX, footY)) {
        return FLAG_NONE;
    }

    u32 type = getUnitType(footX, footY, mLayer);
    u32 kind = getUnitKind(footX, footY, mLayer);

    u16 ix = footX;
    u16 iy = -footY;

    if (type & 0x20000 && mpOwnerSpeed->y <= 0.0f && sensorFlags & BIT_FLAG(21)) {
        int tx = toTile(ix);
        int ty = toTile(iy);
        mVec2_c pos(tx, ty);
        if (((kind >> 16) & 0xff) != 8) {
            dBlockMng_c::m_instance->chikuwaCreate_set(&pos);
        }
    }
    u32 res = 0;
    if (setHatenaBlockHit(sensorFlags, 3, footX, footY)) {
        res |= FLAG_23;
    }
    res |= setBreakBlockHit(sensorFlags, 3, footX, footY);

    return res;
}

int dBc_c::_checkFootSakaType(float x, float y, ulong *type, ulong *kind) {
    u16 tx = toTile(x);
    *type = _getUnitType(tx, toTile(y), mLayer);
    *kind = _getUnitKind(tx, toTile(y), mLayer);

    int res = 0;
    if (*type & 0x20) {
        res = 2;
        if ((*kind & 0xff) == 10) {
            res = 1;
            if (*type & 0x8000) {
                res = 3;
            }
        }
    } else if (*type & 0x8899) {
        res = 1;
        if (*type & 0x100000) {
            res = 3;
        }
    }

    return res;
}

u32 dBc_c::_checkFootSaka(ulong sensorFlags) {
    mGrounded = false;
    u32 uVar13 = mFlags & 0x6000;
    float yOffset;
    switch (getSensorType(getSensorFlags(mpSensorFoot))) {
        case SENSOR_IS_ONE:
            yOffset = ((sBcOne *) mpSensorFoot)->mY / 4096.0f;
            break;
        case SENSOR_IS_MANY:
            yOffset = ((sBcMany *) mpSensorFoot)->mOffset / 4096.0f;
            break;
    }
    ulong type;
    ulong kind;
    float x = mpOwnerPos->x;
    float y = -(mpOwnerPos->y + yOffset);
    int sakaType = _checkFootSakaType(x, y, &type, &kind);
    bool bVar9 = false;
    ulong type2 = 0;
    ulong kind2 = 0;
    float y2;
    if (sakaType == 0) {
        int iy = y;
        u32 tileY = toTile(iy);
        y2 = tileY + 16;
        _checkFootSakaType(x, y2, &type2, &kind2);
        if ((type2 & 0x8899) && (mFlags & 0x4000) && !(sensorFlags & 0x10000) && m_e2 == 1) {
            float shift = std::fmodf(y, 16.0f) - 16.0f;
            if (shift > -2.0f) {
                mpOwnerPos->y += shift;
            }
        }
    } else if (sakaType == 1 || sakaType == 3) {
        int iy = y;
        u32 tileY = toTile(iy);
        y2 = tileY - 0.1f;
        _checkFootSakaType(x, y2, &type2, &kind2);
        if ((type2 & 0x20) && (type2 & 0x8000) && (sakaType != 3)) {
            type2 &= ~BIT_FLAG(5);
        }
        if ((type2 & 0x20) && (type & 0x2000000)) {
            bVar9 = true;
        }
    }
    if (type2 & 0x20) {
        type = type2;
        kind = kind2;
        y = y2;
        sakaType = 2;
    }

    if (sakaType != 2 && sakaType != 3) {
        return FLAG_NONE;
    }

    u32 kindSub = kind & 0xff;
    float ym = std::fmod(x, 16.0f);
    int iy = y;
    u32 ty = toTile(iy);
    float dVar17 = l_saka_data[kindSub][0] + l_saka_data[kindSub][1] * ym + ty;
    float fVar7 = -(mpOwnerPos->y + yOffset);
    if (type & 0x8000) {
        float speed = std::fabs(mpOwnerSpeed->x) + 0.5f;
        if (speed < 1.0f) {
            speed = 1.0f;
        }
        float sy = mpOwnerSpeed->y;
        if (sy > speed) {
            return FLAG_NONE;
        }
        if (uVar13) {
            if (sy <= 0.0f) {
                fVar7 += 4.0f;
            }
            if (fVar7 < dVar17 - 1.0f) {
                return FLAG_NONE;
            }
        } else {
            if (fVar7 < dVar17 - 1.0f) {
                return false;
            }
            if (sy < -4.0f) {
                sy = -4.0f;
            }
            if (sy > 0.5f) {
                sy = 0.5f;
            }
            if (fVar7 > std::fabs(mpOwnerSpeed->x) + 1.0f + -sy + dVar17) {
                return FLAG_NONE;
            }
        }
    } else {
        if (mpOwnerSpeed->y <= 0.0f && uVar13) {
            fVar7 += 4.0f;
        }
        if (fVar7 < dVar17 - 0.6f) {
            return FLAG_NONE;
        }
    }

    if (!uVar13 && !bVar9) {
        if (sakaType == 3 && fVar7 > dVar17 + 8.0f) {
            return FLAG_NONE;
        }
        mVec3_c pos(mpOwnerLastPos->x, mpOwnerLastPos->y + yOffset, 0.0f);
        if (!checkGround(&pos, &pos.y, mLayer, 1, -1)) {
            return FLAG_NONE;
        }
        u32 unitType = getUnitType(pos.x, pos.y, mLayer);
        if (!(unitType & 0x8021)) {
            return FLAG_NONE;
        }
        if (pos.y < -(dVar17 + 16.0f)) {
            return FLAG_NONE;
        }
        int y = mpOwnerLastPos->y + yOffset;
        if (y < (int) pos.y || y > (int) (pos.y + 16.0f)) {
            return FLAG_NONE;
        }
    }

    int dir = getSakaDir();
    s16 prevAngle = mSlopeAngle;
    if (_checkSakaFly(kindSub, sensorFlags)) {
        return FLAG_NONE;
    }

    u32 res = 0x4000;
    if (kindSub == 10) {
        res = 0x2000;
    }
    if (type & 0x8000) {
        res |= 0x200000;
    }
    mSlopeType = 10;
    mSlopeAngle = l_saka_angle[mSlopeType];
    m_e2 = 2;
    if (!(sensorFlags & BIT_FLAG(31))) {
        mpOwnerPos->y = -dVar17 - yOffset;
        mSlopeType = kindSub;
        mSlopeAngle = l_saka_angle[kindSub & 0xff];
        if (kindSub != 10) {
            u8 dir = DIR_LR_R;
            if (mpOwnerSpeed->x < 0.0f) {
                dir = DIR_LR_L;
            }
            m_e2 = getSakaUpDown(dir);
        }
    }
    _checkFootAttr(kind);
    if (prevAngle != 0 && dir != getSakaDir()) {
        mPlayerFlags |= BIT_FLAG(2);
    }
    if (mFootUnitType == 7) {
        mpOwnerSpeed->y = 0.0f;
    }
    mGrounded = true;
    mLastX = x;
    mLastY = y;
    if (mLastUnitType == 0) {
        mLastUnitType = type;
    }

    return res;
}

u32 dBc_c::_checkSakaFly(ulong subkind, ulong sensorFlags) {
    u8 dir = DIR_LR_R;
    if (mpOwnerSpeed->x < 0.0f) {
        dir = DIR_LR_L;
    }
    if (mFlags & 0x4000) {
        if (sensorFlags & 0x10000 && m_e2 == 1 && dir == mDirection && getSakaUpDown(dir, subkind) != 1) {
            return 0x2000;
        } else {
            return 0x0;
        }
    } else {
        if (l_saka_type[subkind] == 4 && nw4r::math::FAbs(mpOwnerSpeed->x) > 1.5f && l_saka_dir[subkind] == dir) {
            return 0x2000;
        } else {
            return 0x0;
        }
    }
}

void dBc_c::_attrNormal() {}

void dBc_c::_attrNuma() {
    if (!(getSensorFlags(mpSensorFoot) & BIT_FLAG(12)) && mpOwnerSpeed->y <= 0.0f) {
        mPushForce.y = -0.21f;
    }
}

void dBc_c::_attrRight() {
    if (mLastUnitKind & 1) {
        mPushForce.x = 1.0f;
    } else {
        mPushForce.x = 0.5f;
    }
}

void dBc_c::_attrLeft() {
    if (mLastUnitKind & 1) {
        mPushForce.x = -1.0f;
    } else {
        mPushForce.x = -0.5f;
    }
}

u32 dBc_c::checkHead(ulong flags) {
    if (mpSensorHead == nullptr) {
        return FLAG_NONE;
    }

    gUnitX = gUnitY = 0xffff;

    u32 res = 0;
    mHeadPrevUnitType = mHeadUnitType;
    mHeadUnitType = 0x10;
    mHeadAttr = 0;
    m_e0 &= ~BIT_FLAG(3);

    if (mpSensorHead != nullptr) {
        ulong sensorFlags = getSensorFlags(mpSensorHead);
        if (flags & 0x1fe000) {
            if (flags & 0x20000) {
                sensorFlags |= BIT_FLAG(31);
            } else if (flags & 0x10000) {
                sensorFlags |= BIT_FLAG(29);
            } else if (flags & 0x8000) {
                sensorFlags |= BIT_FLAG(30);
            } else {
                sensorFlags |= BIT_FLAG(31);
            }
        }

        res = _checkHeadSaka(sensorFlags);
        if (res == 0) {
            mFlippedSlopeType = SAKA_NONE;
            mFlippedSlopeAngle = l_head_saka_angle[mFlippedSlopeType];
            switch (getSensorType(sensorFlags)) {
                case SENSOR_IS_ONE:
                    res = _checkHeadOne((sBcOne *) mpSensorHead, sensorFlags);
                    break;
                case SENSOR_IS_MANY:
                    res = _checkHeadMany((sBcMany *) mpSensorHead, sensorFlags);
                    break;
            }
            if (!(sensorFlags & BIT_FLAG(2))) {
                u32 checkRes = (this->*checkObjHead)(sensorFlags, 0.0f);
                if (checkRes != 0) {
                    res &= 0xc3ffffff;
                    res |= checkRes;
                }
            }
        }
    }

    if (m_e0 & 0x80) {
        m_e0 &= ~(BIT_FLAG(3) | BIT_FLAG(7));
    }
    res &= 0xfc000000;
    mFlags = (mFlags & 0x3ffffff) | res;

    return res;
}


u32 dBc_c::_checkHeadOne(sBcOne *sensor, ulong p) {
    mVec2_c v(mpOwnerPos->x + sensor->mX / 4096.0f, mpOwnerPos->y + sensor->mY / 4096.0f);
    u32 res = _checkHead(v.x, v.y, p) & 0x7fffffff;
    gUnitX = gUnitY = 0xffff;
    res |= _checkHeadBlock(v.x, v.y, p);
    _checkHeadRev(res, v.y, p);
    return res;
}

u32 dBc_c::_checkHeadMany(sBcMany *sensor, ulong p) {
    u32 res = 0;
    float dist = sensor->mOffset / 4096.0f;
    float x, y;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        x = sensor->mInfMargin / 4096.0f;
        y = sensor->mSupMargin / 4096.0f;
    } else {
        x = sensor->mSupMargin / 4096.0f;
        y = sensor->mInfMargin / 4096.0f;
    }
    float currX = x;
    int count1 = 0;
    int count2 = 0;
    mVec2_c v;
    do {
        v.x = mpOwnerPos->x + currX;
        v.y = mpOwnerPos->y + dist;
        res |= _checkHead(v.x, v.y, p);
        if (res & 0x40000000) {
            count2++;
        }
        if (res & 0x3c000000) {
            count1++;
        }
    } while (!checkManyPoint(&currX, y));
    gUnitX = gUnitY = 0xffff;
    if (res & 0x80000000) {
        res &= 0x7fffffff;
        x -= 1.0f;
        y += 1.0f;
    }
    currX = x;
    do {
        v.x = mpOwnerPos->x + currX;
        v.y = mpOwnerPos->y + dist;
        res |= _checkHeadBlock(v.x, v.y, p);
        if (res & 0x40000000) {
            count2++;
        }
    } while (!checkManyPoint(&currX, y));
    _checkHeadRev(res, mpOwnerPos->y + dist, p);
    if (count1 != count2) {
        res &= ~BIT_FLAG(30);
    }
    return res;
}

u32 dBc_c::_checkHead(float x, float y, ulong sensorFlags) {
    if (!_isDifferentPos(x, y)) {
        return FLAG_NONE;
    }

    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);
    if (type == 0 && kind == 0) {
        return FLAG_NONE;
    }
    mVec3_c pos(x, y, 0.0f);

    if (isBGCoin(type)) {
        getBGCoin(type, kind, sensorFlags, &pos, 1);
        return FLAG_NONE;
    }

    if (setWakuCoinAppear(type, kind, sensorFlags, &pos)) {
        return FLAG_NONE;
    }

    if (mpOwnerSpeed->y > 0.0f && _checkBreakUnit(sensorFlags, 2, x, y)) {
        return 0x40000000;
    }

    setBgDamageFlag(3, x, y);

    u32 res = 0;
    if (type & 0x4899) {
        if ((type & 0x14)) {
            res |= 0x80000000;
        }
        bool a;
        if ((type & 0x10) && (sensorFlags & 0x800000)) {
            a = true;
        } else {
            a = false;
        }

        if (a && (sensorFlags & 0x10000000)) {
            return FLAG_NONE;
        }

        if (!(type & 0x2000) || mpOwnerSpeed->y > 0.0f) {
            switch (checkHitMameBlock(x, y, mLayer)) {
                case 0:
                    res |= BIT_FLAG(28);
                    _checkHeadAttr(kind);
                    break;
                case 2:
                    res |= BIT_FLAG(26);
                    _checkHeadAttr(kind);
                    break;
            }
        }
    }

    return res;
}

u32 dBc_c::_checkHeadBlock(float x, float y, ulong sensorFlags) {
    if (!_isDifferentPos(x, y)) {
        return FLAG_NONE;
    }

    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);

    int iy = -y;
    if ((type & 0x2000) && !(mpOwnerSpeed->y > 0.0f && (iy & 0xf) >= 8)) {
        return FLAG_NONE;
    }

    if (mpOwnerSpeed->y < 0.0f && !(sensorFlags & 0x4000000)) {
        return FLAG_NONE;
    }

    u32 res = 0;
    if (setHatenaBlockHit(sensorFlags, 2, x, y)) {
        res |= FLAG_31 | FLAG_26;
    }
    res |= setBreakBlockHit(sensorFlags, 2, x, y);

    return res;
}

void dBc_c::_checkHeadRev(ulong flags, float y, ulong sensorFlags) {
    if (sensorFlags & BIT_FLAG(31)) {
        return;
    }

    if (flags & 0x14000000) {
        int mask = 0xf;
        if (flags & 0x10000000) {
            mask = 0x7;
        }
        s16 iy = y;
        float shift = (iy & ~mask) + 0.1f - y;
        if (shift < 0.0f) {
            mpOwnerPos->y += shift;
        }
    }
}

u32 dBc_c::_checkHeadSaka(ulong sensorFlags) {
    float yOffset;
    switch (getSensorType(getSensorFlags(mpSensorHead))) {
        case SENSOR_IS_ONE:
            yOffset = ((sBcOne *) mpSensorHead)->mY / 4096.0f;
            break;
        case SENSOR_IS_MANY:
            yOffset = ((sBcMany *) mpSensorHead)->mOffset / 4096.0f;
            break;
    }
    float x = mpOwnerPos->x;
    float y = mpOwnerPos->y + yOffset;
    u32 type = getUnitType(x, y, mLayer);
    if (type & 1) {
        u16 iy = toTile(-y) + 16;
        u32 type2 = _getUnitType(x, iy, mLayer);
        if (type2 & 0x40) {
            s16 newY = iy;
            y = -newY;
            type = type2;
        }
    }

    if (type & 0x40) {
        u32 kind = getUnitKind(x, y, mLayer);
        u8 kindSub = kind & 0xff;
        float ym = std::fmod(x, 16.0f);
        int tileY = y / 16.0f;
        float ty = tileY * 16.0f;
        ty += -(l_head_saka_data[kindSub][0] + l_head_saka_data[kindSub][1] * ym);
        if (y >= ty - 0.1f) {
            if (!(sensorFlags & BIT_FLAG(31))) {
                mpOwnerPos->y = ty - yOffset;
                mFlippedSlopeType = kindSub;
                mFlippedSlopeAngle = l_head_saka_angle[kindSub];
            }
            u32 res = 0x8000000;
            if (kindSub == 10) {
                res = 0x4000000;
            }
            _checkHeadAttr(kind);
            return res;
        }
    }

    return FLAG_NONE;
}

u32 dBc_c::checkWall(float *speed) {
    if (mpSensorWall == nullptr) {
        return FLAG_NONE;
    }

    m_e0 &= ~(BIT_FLAG(0) | BIT_FLAG(1));
    float xSpeed;
    if (speed != nullptr) {
        xSpeed = *speed;
    } else {
        xSpeed = mpOwnerSpeed->x;
    }

    int dir = 0;
    if (xSpeed < 0.0f) {
        dir = 1;
    }

    return checkWallCommon(dir, 0);
}

u32 dBc_c::checkWallCommon(int dir, int extraFlags) {
    if (mpSensorWall == nullptr) {
        return FLAG_NONE;
    }

    ulong sensorFlags = getSensorFlags(mpSensorWall);
    ulong flags = sensorFlags | extraFlags;
    mWallPrevUnitType[dir] = mWallAttr[dir];
    mWallUnitType[dir] = 0x10;
    mWallAttr[dir] = 0;
    mAdjacentSlopeAngle = 0;
    u32 res = 0;
    switch (getSensorType(flags)) {
        case SENSOR_IS_ONE:
            res = _checkWallOne((sBcOne *) mpSensorWall, dir, flags);
            break;
        case SENSOR_IS_MANY:
            res = _checkWallMany((sBcMany *) mpSensorWall, dir, flags);
            break;
    }
    if (!(flags & BIT_FLAG(2))) {
        u32 checkRes = (this->*checkObjWall)(flags, dir, 0.0f);
        if (checkRes != 0) {
            res = checkRes;
        }
    }
    static const u8 sc_BgDamageFlag[] = { 0x1, 0x2 };
    u8 flag = sc_BgDamageFlag[dir];
    if (m_e0 & 0x80) {
        m_e0 &= ~(flag | 0x80);
    }
    if (m_e0 & flag) {
        res = FLAG_NONE;
    }
    res &= 0x1fff;
    mFlags &= 0xffffe000;
    mFlags |= res;

    return res;
}

u32 dBc_c::_checkWallOne(sBcOne *sensor, int dir, ulong p) {
    float xOffset;
    if (dir == DIR_LR_L) {
        xOffset = -(sensor->mX / 4096.0f + 1.0f);
    } else {
        xOffset = sensor->mX / 4096.0f;
    }
    mVec2_c pos(mpOwnerPos->x + xOffset, mpOwnerPos->y + sensor->mY / 4096.0f);
    u32 res = _checkWall(pos.x, pos.y, p, dir);
    if (res & 0xc) {
        res |= 0x10 << dir;
    }
    return res;
}

u32 dBc_c::_checkWallMany(sBcMany *sensor, int dir, ulong p) {
    float y, x;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        y = sensor->mInfMargin / 4096.0f;
        x = sensor->mSupMargin / 4096.0f;
    } else {
        y = sensor->mSupMargin / 4096.0f;
        x = sensor->mInfMargin / 4096.0f;
    }
    float dist;
    if (dir == DIR_LR_R) {
        dist = sensor->mOffset / 4096.0f;
    } else {
        dist = -(sensor->mOffset + 0x1000) / 4096.0f;
    }
    u32 res = 0;
    int bVar1 = 1;
    do {
        mVec2_c v;
        v.x = mpOwnerPos->x + dist;
        v.y = mpOwnerPos->y + y;
        u32 r = _checkWall(v.x, v.y, p, dir);
        res |= r;
        if (!(r & 0xc)) {
            bVar1 = 0;
        }
    } while (!checkManyPoint(&y, x));
    if (bVar1 == 1) {
        res |= 0x10 << dir;
    }
    return res;
}

bool dBc_c::_checkCancelWall(float x, float y) {
    float currX = mpOwnerPos->x;
    mVec3_c start(mpOwnerPos->x, y, 0.0f);
    mVec3_c end(x, y, 0.0f);
    nw4r::math::SEGMENT3 seg1(start, end);
    while (currX != x) {
        u32 type = getUnitType(currX, y, mLayer);
        u32 kind = getUnitKind(currX, y, mLayer);
        const float (*sakaTbl)[2] = l_saka_data;
        if (type & 0x60) {
            const float *sakaData = sakaTbl[kind & 0xff];
            float saka = sakaData[1];
            if (type & 0x40) {
                sakaTbl = l_head_saka_data;
                sakaData = sakaTbl[kind & 0xff];
                saka = -sakaData[1];
            }
            if (saka * (end.x - start.x) < 0.0f) {
                float ty = toTile(-y);
                s16 tx = toTile(currX);
                mVec3_c base(tx, -(ty + sakaData[0]), 0.0f);

                nw4r::math::SEGMENT3 seg2(
                    mVec3_c(base.x, base.y, 0.0f),
                    mVec3_c(base.x + 16.0f, base.y - sakaData[1] * 16.0f, 0.0f)
                );
                float dist = nw4r::math::DistSqSegment3ToSegment3(&seg1, &seg2, nullptr, nullptr);
                if (0.1f > dist) {
                    return true;
                }
            }
        }

        sLib::chase(&currX, x, 16.0f);
    }
    return false;
}

u32 dBc_c::_checkWall(float x, float y, ulong flags, int dir) {
    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);
    if (type == 0 && kind == 0) {
        return FLAG_NONE;
    }

    if (_checkCancelWall(x, y)) {
        return FLAG_NONE;
    }

    mVec3_c pos(x, y, 0.0f);
    if (isBGCoin(type)) {
        getBGCoin(type, kind, flags, &pos, 1);
        return FLAG_NONE;
    }

    if (setWakuCoinAppear(type, kind, flags, &pos)) {
        return FLAG_NONE;
    }

    if (_checkBreakUnit(flags, dir, x, y)) {
        return FLAG_8;
    }

    u32 res = 0;
    s8 ridePlrNo;
    if (setHatenaBlockHit(flags, dir, x, y)) {
        res |= FLAG_9;
    }

    u32 blockHit = setBreakBlockHit(flags, dir, x, y);
    if (blockHit != 0) {
        res |= blockHit;
        if (flags & BIT_FLAG(28)) {
            return FLAG_NONE;
        }
    }
    if (type & 0x819) {
        bool hit = false;
        u16 tmpFlags = 0;
        switch (checkHitMameBlock(x, y, mLayer)) {
            case 0:
                tmpFlags = 0x7;
                hit = true;
                break;
            case 2:
                tmpFlags = 0xF;
                hit = true;
                break;
        }
        if (hit) {
            int tmp1 = x * 4096.0f;
            u32 flags2 = tmpFlags << 12;
            int tmp2 = (int) (mpOwnerPos->x * 4096.0f) & ~0xfff;
            int moreFlags;
            if (dir) {
                moreFlags = flags2 - (flags2 & tmp1);
                if (mOwnerPosDelta.x != 0.0f) {
                    int z = -mOwnerPosDelta.x * 4096.0f;
                    if (z < 0x2000) {
                        z = 0x2000;
                    }
                    if (moreFlags > z) {
                        moreFlags = z;
                    }
                }
            } else {
                moreFlags = -(tmp1 & flags2);
                if (mOwnerPosDelta.x != 0.0f) {
                    int z = -mOwnerPosDelta.x * 4096.0f;
                    if (z > -0x2000) {
                        z = -0x2000;
                    }
                    if (moreFlags < z) {
                        moreFlags = z;
                    }
                }
                tmp2 += 0xf00;
            }

            tmp2 += moreFlags;
            if (moreFlags != 0 && !(flags & BIT_FLAG(31))) {
                mpOwnerPos->x = tmp2 / 4096.0f;
            }

            if (moreFlags != 0) {
                res = dir ? res | 2 : res | 1;
            }
            res = dir ? res | 8 : res | 4;
            ridePlrNo = mRidePlrNo;
            if (ridePlrNo != -1) {
                s8 plrNo = getPlrNo(y);
                res = plrNo == ridePlrNo ? res | BIT_FLAG(11) : res | BIT_FLAG(12);
            }

            _checkWallAttr(kind, dir);
        }
    }

    static int scDamageUnit[] = { 0, 1 };
    setBgDamageFlag(scDamageUnit[dir], x, y);

    return res;
}

bool dBc_c::_isDifferentPos(float x, float y) {
    u32 tx = toTile(x);
    u32 ty = toTile(-y);

    if (gUnitX != tx || gUnitY != ty) {
        gUnitX = tx;
        gUnitY = ty;
        return true;
    }

    return false;
}

s8 dBc_c::getPlrNo(float y) {
    if (mRidePlrNo != -1) {
        dAcPy_c *player = daPyMng_c::getPlayer(mRidePlrNo);
        if (player != nullptr && y > player->mPos.y) {
            return getRidePlrNo();
        }
    }

    return getOwningPlrNo();
}

dActor_c *dBc_c::getActor(float y) {
    dActor_c *actor = mpOwner;
    if (mRidePlrNo != -1) {
        actor = daPyMng_c::getPlayer(getPlrNo(y));
    }

    return actor;
}

bool dBc_c::setFootAttr(u8 attr) {
    mFootUnitType = attr;
    mFootAttr = attr << 16;
    return mFootUnitType != 3;
}

bool dBc_c::_checkFootAttr2(ulong data) {
    u8 attr = data >> 16;
    if (attr == 7) {
        data &= ~0x00ff0000;
    }
    return _checkFootAttr(data);
}

bool dBc_c::_checkFootAttr(ulong data) {
    u8 type = data >> 16;
    if (l_attrTable[mFootUnitType] > l_attrTable[type]) {
        mFootUnitType = type;
        mFootAttr = data;
    }
    if (mFootUnitType == 3) {
        return false;
    }
    return true;
}

void dBc_c::_checkHeadAttr(ulong data) {
    u8 type = data >> 16;
    if (l_attrTable[mHeadUnitType] > l_attrTable[type]) {
        mHeadUnitType = type;
        mHeadAttr = data;
    }
}

void dBc_c::_checkWallAttr(ulong data, int dir) {
    u8 type = data >> 16;
    if (l_attrTable[mWallUnitType[dir]] > l_attrTable[type]) {
        mWallUnitType[dir] = type;
        mWallAttr[dir] = data;
    }
}

u16 dBc_c::getFootAttr() {
    return (mFootAttr >> 16) & 0xff;
}

u16 dBc_c::getHeadAttr() {
    return (mHeadAttr >> 16) & 0xff;
}

u16 dBc_c::getWallAttr(int dir) {
    return (mWallAttr[dir] >> 16) & 0xff;
}

int dBc_c::getSakaType() {
    s16 ang = abs(getSakaAngle(DIR_LR_R));
    if (ang < (0 + l_saka_angle[11]) / 2) {
        return 0;
    } else if (ang < (l_saka_angle[11] + l_saka_angle[2]) / 2) {
        return 1;
    } else if (ang < (l_saka_angle[2] + l_saka_angle[0]) / 2) {
        return 2;
    } else if (ang < (l_saka_angle[0] + l_saka_angle[6]) / 2) {
        return 3;
    } else {
        return 4;
    }
}

u32 dBc_c::getSakaDir() {
    return getSakaAngle(DIR_LR_R) > 0 ? DIR_LR_L : DIR_LR_R;
}

u32 dBc_c::getSakaUpDown(u8 dir) {
    int res = getSakaDir() != DIR_LR_R;
    if (dir == DIR_LR_L) {
        res ^= 1;
    }
    return res;
}

u32 dBc_c::getSakaUpDown(u8 dir, ulong subkind) {
    s16 ang = l_saka_angle[subkind];
    if (ang == 0) {
        return 2;
    }
    if (dir == DIR_LR_L) {
        ang = -ang;
    }
    if (ang > 0) {
        return 1;
    }
    return 0;
}

s16 dBc_c::getSakaAngle(u8 dir) {
    s16 ang = 0;
    if ((mFlags & BIT_FLAG(15))) {
        if (mpRc != nullptr) {
            ang = mpRc->mAngle;
        }
    } else {
        ang = mSlopeAngle;
    }
    if (dir == DIR_LR_L) {
        ang = -ang;
    }
    return ang;
}

s16 dBc_c::getSakaAngleBySpeed(float speed) {
    if (speed >= 0.0f) {
        return getSakaAngle(DIR_LR_R);
    } else {
        return getSakaAngle(DIR_LR_L);
    }
}

s16 dBc_c::getSakaMoveAngle(u8 dir) {
    s16 ang = getSakaAngle(DIR_LR_R);
    if (dir == DIR_LR_L) {
        ang += DEG_TO_ANGLE(180);
    }
    return ang;
}

s16 dBc_c::getHeadSakaAngle(u8 dir) {
    s16 ang = mFlippedSlopeAngle;
    if (dir == DIR_LR_L) {
        ang = -ang;
    }
    return ang;
}

s16 dBc_c::getHeadSakaMoveAngle(u8 dir) {
    s16 ang = getHeadSakaAngle(DIR_LR_R);
    if (dir == DIR_LR_L) {
        ang += DEG_TO_ANGLE(180);
    }
    return ang;
}

bool dBc_c::checkBg(float x, float y, u8 layer, u8 p4, ulong flags) {
    if (flags & getUnitType(x, y, layer)) {
        return true;
    }
    return checkObjBg(x, y, p4, layer);
}

int dBc_c::checkHitMameBlock(float x, float y, u8 layer) {
    u32 type = getUnitType(x, y, layer);
    u32 kind = getUnitKind(x, y, layer);
    if (type & BIT_FLAG(11)) {
        int f = 0;
        int ix = x;
        if (ix & 8) {
            f |= 1;
        }
        int iy = -y;
        if (iy & 8) {
            f |= 2;
        }
        u32 masked = kind & (1 << f);
        if (masked & 0xff) {
            return 0;
        } else {
            return 1;
        }
    }
    return 2;
}

bool dBc_c::checkBgMameBlock(float x, float y, u8 layer) {
    switch (checkHitMameBlock(x, y, layer)) {
        case 0:
            return true;
        case 2:
            if (getUnitType(x, y, layer) & 0x819) {
                return true;
            }
        default:
            return false;
    }
}

u32 dBc_c::getUnitType(float x, float y, u8 layer) {
    s16 tx = x;
    s16 ty = -y;
    return _getUnitType(tx, ty, layer);
}

u32 dBc_c::getUnitKind(float x, float y, u8 layer) {
    s16 tx = x;
    s16 ty = -y;
    return _getUnitKind(tx, ty, layer);
}

u32 dBc_c::_getUnitType(u16 x, u16 y, u8 layer) {
    return dBg_c::m_bg_p->GetUnitTypeInfo(x, y, layer);
}

u32 dBc_c::_getUnitKind(u16 x, u16 y, u8 layer) {
    return dBg_c::m_bg_p->GetUnitKindInfo(x, y, layer);
}

u8 dBc_c::getActorKind() {
    if (mpOwner != nullptr) {
        return mpOwner->mKind;
    }
    return 0;
}

u32 dBc_c::checkRide() {
    return mFlags & (BIT_FLAG(15) | BIT_FLAG(16));
}

bool dBc_c::isFoot() {
    return mFlags & FLAG_FOOT;
}

u32 dBc_c::checkRidePlayer(dActor_c *player, ulong flags) {
    daPlBase_c *pl = (daPlBase_c *) player;
    u32 res = 0;
    if (mpRc != nullptr) {
        u32 rcFlags = mpRc->mFlags;
        bool rideCheckEnable = pl->isRideCheckEnable();
        if (!rideCheckEnable) {
            rcFlags |= 1;
        }
        if (mpRc->check(flags, rcFlags, 0) && !(rcFlags & 1)) {
            res |= BIT_FLAG(15);
            mFlags |= BIT_FLAG(15);
            if (getSakaType() != 0) {
                res |= BIT_FLAG(14);
                mFlags |= BIT_FLAG(14);
            }
            dRide_ctr_c *rideCtr = mpRc->getRide();
            if (rideCtr != nullptr) {
                if (rideCtr->mFlags & BIT_FLAG(15)) {
                    res |= BIT_FLAG(18);
                    mFlags |= BIT_FLAG(18);
                }
                if (rideCtr->mFlags & BIT_FLAG(17)) {
                    res |= BIT_FLAG(19);
                    mFlags |= BIT_FLAG(19);
                }
                if (rideCtr->mFlags & BIT_FLAG(18)) {
                    res |= BIT_FLAG(20);
                    mFlags |= BIT_FLAG(20);
                }
                if (rideCtr->mFlags & BIT_FLAG(20)) {
                    res |= BIT_FLAG(17);
                    mFlags |= BIT_FLAG(17);
                }
                if (pl->isStatus(daPlBase_c::STATUS_HIP_ATTACK_FALL)) {
                    rideCtr->m_46 |= 1;
                }
                if (rideCtr->mSubType) {
                    _checkFootAttr(rideCtr->mSubType << 16);
                }
                if (rideCtr->mFlags & BIT_FLAG(9)) {
                    res &= ~(BIT_FLAG(14) | BIT_FLAG(15));
                    mFlags &= ~(BIT_FLAG(14) | BIT_FLAG(15));
                }
                mpBgcSave[BC_SIDE_FOOT] = nullptr;
            }
        }
    }
    return res;
}

u32 dBc_c::checkBgPlrUD(dActor_c *player) {
    daPlBase_c *pl = (daPlBase_c *) player;
    u32 flags = checkFoot();
    flags |= checkRidePlayer(player, flags);
    if (pl->isStatus(daPlBase_c::STATUS_BIG_JUMP)) {
        flags |= BIT_FLAG(15);
    }
    flags |= checkHead(flags);
    return flags;
}

u32 dBc_c::checkBgPlrLR(dActor_c *player) {
    ulong sensorFlags = getSensorFlags(mpSensorWall);
    int dir = DIR_LR_R;
    if (mOwnerPosDelta.x < 0.0f) {
        dir = DIR_LR_L;
    }
    u32 mameBlock = checkBgMameBlockPlr(dir);
    dir ^= 1;
    mameBlock |= checkBgMameBlockPlr(dir);
    if (mPlayerFlags & BIT_FLAG(3)) {
        mameBlock = (mameBlock >> 4) & 3;
    }
    if ((mameBlock & 3) == 3 || mFlags & BIT_FLAG(10)) {
        sensorFlags |= BIT_FLAG(31);
        player->mPos.x += 1.0f;
    }
    if ((mameBlock & 3) == 3) {
        mFlags |= BIT_FLAG(10);
    } else if (mameBlock == 0) {
        mFlags &= ~BIT_FLAG(10);
    }
    u32 res = sensorFlags;
    static const u32 scMask1[] = { 0x2A, 0x15 };
    static const u32 scMask2[] = { 0x80, 0x40 };
    dir ^= 1;
    if (mPrevFlags & scMask1[dir] && !(mPrevFlags & scMask2[dir])) {
        res |= BIT_FLAG(31);
    }
    u32 wall1 = checkWallCommon(dir, res);
    if (wall1 & 0x3f && !(wall1 & 0xc0)) {
        sensorFlags |= BIT_FLAG(31);
    }

    sBcMany *sensor = (sBcMany *) mpSensorWall;
    sensor->mFlags &= ~BIT_FLAG(25);

    u32 flags = wall1 | checkWallCommon(dir ^ 1, sensorFlags & ~BIT_FLAG(25));
    mFlags |= flags;
    return flags;
}

u32 dBc_c::checkBgMameBlockPlr(u8 dir) {
    sBcMany *sensor = (sBcMany *) mpSensorWall;
    float infF;
    float supF;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        infF = sensor->mInfMargin / 4096.0f;
        supF = sensor->mSupMargin / 4096.0f;
    } else {
        infF = sensor->mSupMargin / 4096.0f;
        supF = sensor->mInfMargin / 4096.0f;
    }
    float offsetX;
    if (dir == DIR_LR_L) {
        offsetX = -sensor->mOffset / 4096.0f;
    } else {
        offsetX = (sensor->mOffset - 0x1000) / 4096.0f;
    }
    float x = mpOwnerPos->x + offsetX;
    float y = mpOwnerPos->y + infF;
    float baseY = mpOwnerPos->y + supF;
    BOOL cond = TRUE;
    u32 res = 0;
    u32 checkRes;
    do {
        checkRes = checkBgMameBlock(x, y, mLayer);
        if (checkRes) {
            res |= 1 << dir;
        }
        if (!checkRes) {
            cond = FALSE;
        }
    } while (!checkManyPoint(&y, baseY));
    if (cond == TRUE) {
        res |= 0x10 << dir;
    }
    return res;
}

u32 dBc_c::checkBgPlr(dActor_c *player) {
    mPrevFlags = mFlags;
    mLayer = player->mLayer;
    clearDamage();
    mOwnerPosDelta.x = mpOwnerPos->x - mpOwnerLastPos->x;
    mOwnerPosDelta.y = mpOwnerPos->y - mpOwnerLastPos->y;
    if (mOwnerPosDelta.y > 0.0f) {
        if (mOwnerPosDelta.y < 1.0f) {
            mOwnerPosDelta.y = 1.0f;
        }
    } else {
        if (mOwnerPosDelta.y > -1.0f) {
            mOwnerPosDelta.y = -1.0f;
        }
    }
    u32 flags = checkBgPlrUD(player);
    float prevX = mpOwnerPos->x;
    flags |= checkBgPlrLR(player);
    if (flags & (BIT_FLAG(15) | BIT_FLAG(16)) && prevX != mpOwnerPos->x) {
        int dir = DIR_LR_R;
        if (mpOwnerPos->x < prevX) {
            dir = DIR_LR_L;
        }
        u16 ang = getSakaMoveAngle(dir);
        if (ang != 0) {
            mpOwnerPos->y += (mpOwnerPos->x - prevX) * (mAng(ang).sin() / mAng(ang).cos());
        }
    }
    checkRideAgain(player, flags);
    return flags;
}

bool dBc_c::checkRideAgain(dActor_c *player, ulong flags) {
    daPlBase_c *pl = (daPlBase_c *) player;
    if (mpRc == nullptr || !(mFlags & 3) || !(mFlags & BIT_FLAG(15))) {
        return 0;
    }

    if (mpRc->mRideType == 4) {
        dRide_ctr_c *rideCtr = mpRc->getRide();
        if (rideCtr != nullptr) {
            s16 diff = rideCtr->mRotation - rideCtr->m_70;
            if (diff > 0) {
                if (mFlags & BIT_FLAG(0) && !(mFlags & BIT_FLAG(6))) {
                    return 1;
                }
            } else {
                if (mFlags & BIT_FLAG(1) && !(mFlags & BIT_FLAG(7))) {
                    return 1;
                }
            }
        }
    }
    u32 v = 0;
    if (!pl->isRideCheckEnable()) {
        v |= 1;
    }
    if (!mpRc->check2(flags & 0x1f6000, v, 0)) {
        mFlags &= ~BIT_FLAG(15);
    }
    return true;
}

bool dBc_c::checkDokanDown(mVec3_c *warpPos, int *nextGotoID) {
    sBcMany *sensor = (sBcMany *) mpSensorFoot;
    float infF;
    float supF;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        infF = sensor->mInfMargin / 4096.0f;
        supF = sensor->mSupMargin / 4096.0f;
    } else {
        infF = sensor->mSupMargin / 4096.0f;
        supF = sensor->mInfMargin / 4096.0f;
    }

    if (std::fabs(supF - infF) > 31.0f) {
        return false;
    }

    u32 type = getUnitType(mpOwnerPos->x + infF, mpOwnerPos->y, mLayer);
    u32 kind = getUnitKind(mpOwnerPos->x + infF, mpOwnerPos->y, mLayer);
    u32 kindSub = kind & 0xff;

    if (!(type & BIT_FLAG(16))) {
        return false;
    }

    u16 tileX = mpOwnerPos->x + infF;
    u16 tileY = -mpOwnerPos->y;
    u16 x = toTile(tileX);

    switch (kindSub) {
        case 0:
            x += 32;
            break;
        case 1:
            x += 16;
            break;
        case 16:
            x += 16;
            if (!(mPlayerFlags & BIT_FLAG(3))) {
                return false;
            }
            break;
        default:
            return false;
    }
    u16 a = mpOwnerPos->x + supF;
    if (a < x) {
        if (kindSub == 16) {
            warpPos->x = x - 8;
        } else {
            warpPos->x = x - 16;
        }
        warpPos->y = -toTile(tileY);
        warpPos->z = mpOwnerPos->z;
        int file = dScStage_c::getInstance()->mCurrFile;
        if (dNext_c::m_instance->searchNextNum(file, warpPos->x, warpPos->y, nextGotoID)) {
            if (kindSub == 16) {
                mRelatedDokan = true;
                warpPos->y -= 16.0f;
            } else {
                mRelatedDokan = false;
                warpPos->y -= 32.0f;
            }
            return true;
        }
    }

    return false;
}

bool dBc_c::checkDokanUp(mVec3_c *warpPos, int *nextGotoID) {
    sBcMany *sensor = (sBcMany *) mpSensorHead;
    float infF;
    float supF;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        infF = sensor->mInfMargin / 4096.0f;
        supF = sensor->mSupMargin / 4096.0f;
    } else {
        infF = sensor->mSupMargin / 4096.0f;
        supF = sensor->mInfMargin / 4096.0f;
    }

    if (std::fabs(supF - infF) > 31.0f) {
        return false;
    }

    u16 tileX = mpOwnerPos->x + infF;
    u16 tileY = -(mpOwnerPos->y + sensor->mOffset / 4096.0f + 1.0f);

    u32 type = _getUnitType(tileX, tileY, mLayer);
    if (!(type & BIT_FLAG(16))) {
        return false;
    }

    u32 kind = _getUnitKind(tileX, tileY, mLayer);
    u32 kindSub = kind & 0xff;

    u16 x = toTile(tileX);

    switch (kindSub) {
        case 2:
            x += 32;
            break;
        case 3:
            x += 16;
            break;
        case 18:
            x += 16;
            if (!(mPlayerFlags & BIT_FLAG(3))) {
                return false;
            }
            break;
        default:
            return false;
    }
    u16 a = mpOwnerPos->x + supF;
    if (a < x) {
        if (kindSub == 18) {
            warpPos->x = x - 8;
        } else {
            warpPos->x = x - 16;
        }
        warpPos->y = -toTile(tileY);
        warpPos->z = mpOwnerPos->z;
        int file = dScStage_c::getInstance()->mCurrFile;
        if (dNext_c::m_instance->searchNextNum(file, warpPos->x, warpPos->y, nextGotoID)) {
            if (kindSub == 18) {
                mRelatedDokan = true;
            } else {
                mRelatedDokan = false;
                warpPos->y -= 16.0f;
            }
            return true;
        }
    }

    return false;
}

bool dBc_c::checkDokanLR(mVec3_c *pos, u8 dir, int *nextGotoID, float a, float b) {
    sBcMany *sensor = (sBcMany *) mpSensorWall;

    float ofs[2];
    if (sensor->mInfMargin < sensor->mSupMargin) {
        ofs[0] = mpOwnerPos->y + sensor->mInfMargin / 4096.0f + a;
        ofs[1] = mpOwnerPos->y + sensor->mSupMargin / 4096.0f + b;
    } else {
        ofs[0] = mpOwnerPos->y + sensor->mSupMargin / 4096.0f + a;
        ofs[1] = mpOwnerPos->y + sensor->mInfMargin / 4096.0f + b;
    }

    int tile1;
    int tile2;
    int tile3;
    float x = mpOwnerPos->x;
    if (dir == DIR_LR_R) {
        tile1 = 8;
        tile2 = 9;
        tile3 = 24;
        x += sensor->mOffset / 4096.0f + 1.0f;
    } else {
        tile1 = 10;
        tile2 = 11;
        tile3 = 26;
        x += -(sensor->mOffset / 4096.0f + 1.0f + 1.0f);
    }

    u32 kinds[2];
    u32 types[2];
    for (int i = 0; i < 2; i++) {
        kinds[i] = getUnitKind(x, ofs[i], mLayer) & 0xff;
        types[i] = getUnitType(x, ofs[i], mLayer);
    }

    if (!(types[0] & BIT_FLAG(16))) {
        return false;
    }

    if (kinds[0] == tile3) {
        if (!(mPlayerFlags & 8)) {
            return false;
        }
        if (kinds[1] != tile3) {
            return false;
        }
    } else {
        if (kinds[0] == tile2) {
            if (kinds[1] != tile1 && kinds[1] != tile2) {
                return false;
            }
        } else {
            return false;
        }
    }

    s16 tx = toTile(x);
    pos->x = tx;
    s16 ty = toTile(-ofs[0]) + 16;
    pos->y = -ty;
    pos->z = mpOwnerPos->z;
    if (dNext_c::m_instance->searchNextNum(dScStage_c::getInstance()->mCurrFile, pos->x, pos->y + 1.0f, nextGotoID)) {
        if (kinds[0] == tile3) {
            mRelatedDokan = true;
            pos->x += 8.0f;
        } else {
            mRelatedDokan = false;
            if (!dir) {
                pos->x += 16.0f;
            }
        }
        return true;
    }

    return false;
}

u32 dBc_c::checkVine(sBcMany *bc) {
    if (mpOwner == nullptr) {
        return false;
    }

    float y;
    if (bc->mInfMargin < bc->mSupMargin) {
        y = bc->mSupMargin / 4096.0f;
    } else {
        y = bc->mInfMargin / 4096.0f;
    }

    static const u32 scVineHitFlag[] = { BIT_FLAG(1), BIT_FLAG(3), BIT_FLAG(0), BIT_FLAG(2), BIT_FLAG(4), BIT_FLAG(5) };
    mVec3_c segments[6];

    float ofs = bc->mOffset / 4096.0f;

    float base = mpOwnerPos->y + y;
    float bottom = mpOwnerPos->y + 1.0f;
    float right = mpOwnerPos->x + ofs;
    float left = mpOwnerPos->x - (ofs + 1.0f);

    segments[0].set(right, base, 0.0f);
    segments[1].set(right, bottom, 0.0f);
    segments[2].set(left, base, 0.0f);
    segments[3].set(left, bottom, 0.0f);

    segments[4].set(right, base + 1.8f, 0.0f);
    segments[5].set(left, base + 1.8f, 0.0f);

    u32 flags = 0;
    bool cond = false;
    mFenceType = 0;
    for (int i = 0; i < 6; i++) {
        u32 type = getUnitType(segments[i].x, segments[i].y, mpOwner->mLayer);
        u32 kind = getUnitKind(segments[i].x, segments[i].y, mpOwner->mLayer) & 0xff;
        if (type & BIT_FLAG(10)) {
            flags |= scVineHitFlag[i];
            if (kind == 1) {
                mFenceType = 1;
            } else if (kind >= 2) {
                mFenceType = 2;
            }
        }
    }

    dBg_ctr_c *bg;
    dBg_ctr_c *hitBg = nullptr;
    for (bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (
            (mAmiLine & bg->mAmiLine) != 0 &&
            *mpLayer == bg->mLayer &&
            bg->m_d4 == 0 &&
            (bg->mType == 8 || bg->mType == 9)
        ) {
            for (int i = 0; i < 6; i++) {
                if (
                    !(flags & scVineHitFlag[i]) &&
                    bg->checkPointInRotObjBg(segments[i], 0.0f) &&
                    bg->mpActor != nullptr
                ) {
                    flags |= scVineHitFlag[i];
                    if (bg->mType == 8) {
                        mFenceType = 2;
                    } else {
                        mFenceType = 0;
                    }
                    cond = true;
                    hitBg = bg;
                }
            }
        }
        if ((flags & 0x3f) == 0x3f) {
            break;
        }
    }

    if (mPlayerFlags & BIT_FLAG(0) && flags != 0) {
        if (!(flags & (BIT_FLAG(0) | BIT_FLAG(1)))) {
            if (!cond) {
                s16 ty = toTile(base);
                ty -= y;
                mpOwnerPos->y = ty;
            } else {
                if (mpOwnerPos->y > mFenceY) {
                    mpOwnerPos->y = mFenceY;
                }
            }
        }
        if (hitBg != nullptr && mpOwner->mKind == dActor_c::STAGE_ACTOR_PLAYER) {
            hitBg->setLinkNetPlayer(this);
            m_34.x = mpOwnerPos->x - hitBg->m_58.x;
            m_34.y = mpOwnerPos->y - hitBg->m_58.y;
        }
    }
    mFenceY = mpOwnerPos->y;
    mpFenceCollision = hitBg;
    return flags;
}

bool dBc_c::checkPole(sBcMany *bc) {
    float y;
    if (bc->mInfMargin < bc->mSupMargin) {
        y = mpOwnerPos->y + bc->mSupMargin / 4096.0f;
    } else {
        y = mpOwnerPos->y + bc->mInfMargin / 4096.0f;
    }

    float xEnd = mpOwnerPos->x + bc->mOffset / 4096.0f;
    float xCurr = mpOwnerPos->x - (bc->mOffset / 4096.0f + 1.0f);
    do {
        u32 kind = getUnitKind(xCurr, y, mLayer);
        u8 kindSub2 = kind >> 16;
        if (kindSub2 != 9) {
            return false;
        }
    } while (!checkManyPoint(&xCurr, xEnd));
    return true;
}

bool dBc_c::checkObjBgWallVsPlayer(nw4r::math::SEGMENT3 &segment) {
    int res = FALSE;
    mVec3_c start = segment.mStart;
    ulong sensorFlags = getSensorFlags(mpSensorWall);
    BOOL cond = FALSE;
    if (segment.mStart.x > segment.mEnd.x) {
        cond = TRUE;
    }
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        bool cond2 = true;
        if (!cond) {
            mVec2_c unk(bg->m_a0.x, bg->m_a0.y);
            int tmp = unk.x < segment.mStart.x;
            if (tmp) {
                cond2 = false;
            }
        } else {
            mVec2_c unk(bg->m_a0.x, bg->m_a0.y);
            int tmp = unk.x > segment.mStart.x;
            if (tmp) {
                cond2 = false;
            }
        }
        if (
            cond2 &&
            bg->fn_80080e40(this, sensorFlags, false) &&
            bg->m_d4 == 0 &&
            (bg->mType < 5 || bg->mType > 9) &&
            bg->checkLineInRotObjBg(segment, nullptr, true)
        ) {
            if (bg->checkPointInRotObjBg(start, 0.0f)) {
                segment.mEnd = segment.mStart;
            }
            res = TRUE;
        }
    }
    return res;
}

bool dBc_c::checkWallPlayer(const mVec3_c *prev, const mVec3_c *curr, float *wallX) {
    mVec3_c start(prev->x, prev->y, 0.0f);
    mVec3_c end(curr->x, curr->y, 0.0f);

    bool cond = false;
    float x = 0.0f;
    nw4r::math::SEGMENT3 seg(start, end);
    bool isHit = checkObjBgWallVsPlayer(seg);
    if (isHit) {
        cond = true;
        x = seg.mEnd.x;
        end = seg.mEnd;
        if (start == end) {
            if (wallX != nullptr) {
                *wallX = x;
            }
            return true;
        }
    }

    float slope = std::fabs((end.y - start.y) / (end.x - start.x));
    float currX = start.x;
    float currY = start.y;
    float endX = end.x;

    s16 tileX, tileY, quarterTileX, quarterTileY;
    tileX = quarterTileX = dBg_c::m_bg_p->getMaxLeftPos();
    tileY = quarterTileY = dBg_c::m_bg_p->getD();

    while (currX != endX) {
        sLib::chase(&currX, endX, 1.0f);
        if (quarterTileX != toQuarterTileIdx(currX) || quarterTileY != toQuarterTileIdx(currY)) {
            quarterTileX = toQuarterTileIdx(currX);
            quarterTileY = toQuarterTileIdx(currY);
            switch (checkHitMameBlock(currX, currY, mLayer)) {
                case 0:
                    if (wallX != nullptr) {
                        *wallX = currX;
                    }
                    return true;
                case 2: {
                    if (tileX != toTileIdx(currX) || tileY != toTileIdx(currY)) {
                        tileX = toTileIdx(currX);
                        tileY = toTileIdx(currY);
                        u32 type = getUnitType(currX, currY, mLayer);
                        u32 kind = getUnitKind(currX, currY, mLayer);
                        if (type & 0x819) {
                            if (wallX != nullptr) {
                                *wallX = currX;
                            }
                            return true;
                        }
                    }
                }
                default:
                    break;
            }
        }
        currY += slope;
    }
    if (cond) {
        if (wallX != nullptr) {
            *wallX = x;
        }
        return true;
    }
    return false;
}

bool dBc_c::checkObjBgRoofVsPlayer(nw4r::math::SEGMENT3 &segment) {
    int res = FALSE;
    mVec3_c start = segment.mStart;
    ulong sensorFlags = getSensorFlags(mpSensorHead);

    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        mVec2_c unk(bg->m_a0.x, bg->m_a0.y);
        int tmp = unk.y >= segment.mStart.y;
        if (
            tmp &&
            bg->fn_80080e40(this, sensorFlags, false) &&
            bg->m_d4 == 0 &&
            (bg->mType < 5 || bg->mType > 9) &&
            bg->checkLineInRotObjBg(segment, nullptr, true)
        ) {
            if (bg->checkPointInRotObjBg(start, 0.0f)) {
                segment.mEnd = segment.mStart;
            }
            res = TRUE;
        }
    }
    return res;
}

bool dBc_c::checkRoofPlayer(const mVec3_c *curr, float *roofY) {
    mVec3_c start(curr->x, curr->y, 0.0f);
    mVec3_c end(curr->x, curr->y + 256.0f, 0.0f);

    float y = 0.0f;
    BOOL cond = FALSE;
    nw4r::math::SEGMENT3 seg(start, end);
    bool isHit = checkObjBgRoofVsPlayer(seg);
    if (isHit) {
        cond = TRUE;
        end = seg.mEnd;
        y = seg.mEnd.y;
    }

    float currX = curr->x;
    float currY = curr->y;
    float endY = end.y;

    while (endY >= currY) {
        u32 type = getUnitType(currX, currY, mLayer);
        u32 kind = getUnitKind(currX, currY, mLayer);
        u16 tileY = toTile(-currY);
        if (type & 0x40) {
            cond = TRUE;
            u8 subKind = kind & 0xff;
            int currYTile = curr->y * 4096.0f;
            int base = l_head_saka_data[subKind][0] * 4096.0f;
            int comb = base + (currYTile & 0xFFFF) * l_head_saka_data[subKind][1];
            y = -(tileY + comb / 4096.0f);
            break;
        }
        if (type & 0x4899) {
            switch (checkHitMameBlock(currX, currY, mLayer)) {
                case 0:
                    cond = true;
                    y = -(toQuarterTile(-currY) + 8);
                    break;
                case 2:
                    cond = true;
                    y = -(tileY + 16);
                    break;
                default:
                    break;
            }
            if (cond == TRUE) {
                break;
            }
        }
        currY += 8.0f;
    }
    if (cond) {
        if (y < start.y) {
            y = start.y;
        }
        if (roofY != nullptr) {
            *roofY = y;
        }
        return true;
    }
    return false;
}

u32 dBc_c::checkFootEnm() {
    if (mpSensorFoot == nullptr) {
        return 0;
    }

    u32 flags = mFlags;
    u32 res = checkFoot();
    if (mpRc != nullptr) {
        if (mpRc->check(res, 0, 0)) {
            res |= BIT_FLAG(15);
            mFlags |= BIT_FLAG(15);
            u16 attr = getFootAttr();
            if (attr == 12 && !(flags & BIT_FLAG(15)) && mpOwner != nullptr) {
                mVec3_c efPos = mpOwner->mPos;
                efPos.z = 5500.0f;
                mEf::createEffect("Wm_en_spsmoke", 0, &efPos, nullptr, nullptr);
            }
        }
    }
    return res;
}

u32 dBc_c::checkWallEnm(float *speed) {
    if (mpSensorWall == nullptr) {
        return 0;
    }

    u32 res = checkWall(speed);
    m_4c = mpOwnerPos->x;
    return res;
}

static dBc_c::checkObjFootFunc objBgCheckFuncTblF[3] = {
    &dBc_c::_checkObjFoot,
    &dBc_c::_checkObjFootLoop,
    &dBc_c::_checkObjFootLoop
};

static dBc_c::checkObjHeadFunc objBgCheckFuncTblH[3] = {
    &dBc_c::_checkObjHead,
    &dBc_c::_checkObjHeadLoop,
    &dBc_c::_checkObjHeadLoop
};

static dBc_c::checkObjWallFunc objBgCheckFuncTblW[3] = {
    &dBc_c::_checkObjWall,
    &dBc_c::_checkObjWallLoop,
    &dBc_c::_checkObjWallLoop
};

void dBc_c::setObjBgCheckFunc(int loopType) {
    checkObjFoot = objBgCheckFuncTblF[loopType];
    checkObjHead = objBgCheckFuncTblH[loopType];
    checkObjWall = objBgCheckFuncTblW[loopType];
}

bool dBc_c::getFootOfs(mVec3_c *ofs) {
    if (mpSensorFoot != nullptr) {
        switch (getSensorType(getSensorFlags(mpSensorFoot))) {
            case SENSOR_IS_ONE: {
                sBcOne *sensor = (sBcOne *) mpSensorFoot;
                ofs->x = sensor->mX / 4096.0f;
                ofs->y = sensor->mX / 4096.0f;
                ofs->z = sensor->mY / 4096.0f;
                break;
            }
            case SENSOR_IS_MANY: {
                sBcMany *sensor = (sBcMany *) mpSensorFoot;
                if (sensor->mInfMargin < sensor->mSupMargin) {
                    ofs->x = sensor->mInfMargin / 4096.0f;
                    ofs->y = sensor->mSupMargin / 4096.0f;
                } else {
                    ofs->x = sensor->mSupMargin / 4096.0f;
                    ofs->y = sensor->mInfMargin / 4096.0f;
                }
                ofs->z = sensor->mOffset / 4096.0f;
                break;
            }
        }
        return true;
    }

    return false;
}

bool dBc_c::getHeadOfs(mVec3_c *ofs) {
    if (mpSensorHead != nullptr) {
        switch (getSensorType(getSensorFlags(mpSensorHead))) {
            case SENSOR_IS_ONE: {
                sBcOne *sensor = (sBcOne *) mpSensorHead;
                ofs->x = sensor->mX / 4096.0f;
                ofs->y = sensor->mX / 4096.0f;
                ofs->z = sensor->mY / 4096.0f;
                break;
            }
            case SENSOR_IS_MANY: {
                sBcMany *sensor = (sBcMany *) mpSensorHead;
                if (sensor->mInfMargin < sensor->mSupMargin) {
                    ofs->x = sensor->mInfMargin / 4096.0f;
                    ofs->y = sensor->mSupMargin / 4096.0f;
                } else {
                    ofs->x = sensor->mSupMargin / 4096.0f;
                    ofs->y = sensor->mInfMargin / 4096.0f;
                }
                ofs->z = sensor->mOffset / 4096.0f;
                break;
            }
        }
        return true;
    }

    return false;
}

bool dBc_c::getWallOfs(mVec3_c *ofs, int dir) {
    if (mpSensorWall != nullptr) {
        switch (getSensorType(getSensorFlags(mpSensorWall))) {
            case SENSOR_IS_ONE: {
                sBcOne *sensor = (sBcOne *) mpSensorWall;
                ofs->x = sensor->mX / 4096.0f;
                ofs->y = sensor->mY / 4096.0f;
                ofs->z = sensor->mY / 4096.0f;
                break;
            }
            case SENSOR_IS_MANY: {
                sBcMany *sensor = (sBcMany *) mpSensorWall;
                ofs->x = sensor->mOffset / 4096.0f;
                if (sensor->mInfMargin < sensor->mSupMargin) {
                    ofs->y = sensor->mInfMargin / 4096.0f;
                    ofs->z = sensor->mSupMargin / 4096.0f;
                } else {
                    ofs->y = sensor->mSupMargin / 4096.0f;
                    ofs->z = sensor->mInfMargin / 4096.0f;
                }
                break;
            }
        }
        if (dir != DIR_LR_R) {
            ofs->x = -ofs->x - 1.0f;
        }
        return true;
    }

    return false;
}

void dBc_c::setRideOnObjBg(dBg_ctr_c *ctr, const mVec3_c &pos) {
    mpBgcSave[BC_SIDE_FOOT] = ctr;
    m_34.x = pos.x - ctr->m_58.x;
    m_34.y = pos.y - ctr->m_58.y;
}

u32 dBc_c::_checkObjFootLoop(ulong flags, float x) {
    u32 res = _checkObjFoot(flags, 0.0f);
    if (res == 0) {
        res = _checkObjFoot(flags, dBg_c::m_bg_p->mLoopOffsetX);
    }
    if (res == 0) {
        res = _checkObjFoot(flags, -dBg_c::m_bg_p->mLoopOffsetX);
    }
    return res;
}

bool dBc_c::checkFootHitObjBg(dBg_ctr_c *ctr, float loopOffsX, mVec3_c footLine, mVec3_c *ret) {
    if (ctr->m_c8 == 1) {
        mVec3_c center((footLine.x + footLine.y) / 2.0f, footLine.z, 0.0f);
        if (ctr->checkPointInRotObjBg(center, loopOffsX)) {
            float dx = ctr->m_58.x - center.x;
            float y = nw4r::math::FSqrt(ctr->getRadius() * ctr->getRadius() - dx * dx);
            s16 ang = cM::atan2s(dx, y);
            if (std::fabs((double) ang) < DEG_TO_ANGLE(70)) {
                mSlopeAngle = ang;
                ret->set(mpOwnerPos->x, y + ctr->m_58.y, mpOwnerPos->z);
                return true;
            }
        }
    } else {
        s16 rotation = *ctr->mRotation;
        if (rotation == 0) {
            if (
                footLine.z <= ctr->getTop() &&
                footLine.z >= ctr->getBottom() &&
                footLine.x <= loopOffsX + ctr->getRight() &&
                footLine.y >= loopOffsX + ctr->getLeft()
            ) {
                mSlopeAngle = 0;
                ret->set(mpOwnerPos->x, ctr->getTop(), mpOwnerPos->z);
                return true;
            }
        } else {
            footLine.set((footLine.y + footLine.x) / 2.0f, footLine.z, 0.0f);
            if (!ctr->fn_80080880(footLine.x, footLine.x, loopOffsX)) {
                return false;
            }
            if (ctr->checkPointInRotObjBg(footLine, loopOffsX)) {
                static const int sc_point_data[] = { 3, 2, 1, 0 };
                u8 rotIndex = (rotation >> 14) & 3;
                mVec2_c corner = ctr->m_60[sc_point_data[rotIndex]];
                mVec2_c edge;
                s16 ang;
                if (corner.x < footLine.x) {
                    edge = ctr->m_60[sc_point_data[(rotIndex + 1) & 3]] - corner;
                    ang = abs(cM::atan2s(edge.x, -edge.y)) - 0x4000;
                } else {
                    edge = ctr->m_60[sc_point_data[(rotIndex - 1) & 3]] - corner;
                    ang = -(abs(cM::atan2s(edge.x, -edge.y)) - 0x4000);
                }

                if (std::fabs((double) ang) < DEG_TO_ANGLE(70) && edge.x != 0.0f) {
                    float y = edge.y * std::fabs(footLine.x - corner.x) / std::fabs(edge.x);
                    y += corner.y;
                    edge.normalise();
                    mAng(ang).cos();
                    mSlopeAngle = ang;
                    ret->set(mpOwnerPos->x, y, mpOwnerPos->z);
                    return true;
                }
            }
        }
    }
    return false;
}

u32 dBc_c::_checkObjFoot(ulong flags, float loopOffsX) {
    mVec3_c ofs;
    if (!getFootOfs(&ofs)) {
        return 0;
    }
    u32 res = 0;
    u32 moreFlags;
    mVec3_c oPos = *mpOwnerPos;
    mVec3_c footLine(ofs.x + oPos.x, ofs.y + oPos.x, ofs.z + oPos.y); // {left, right, y}
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (!bg->fn_80080e40(this, flags, 3)) {
            continue;
        }
        mVec3_c anotherPos;
        mVec3_c hitPos;
        if (checkFootHitObjBg(bg, loopOffsX, footLine, &hitPos)) {
            mVec2_c sum = (bg->m_60[0] + bg->m_60[2]) / 2.0f;
            anotherPos.set(sum.x + loopOffsX, sum.y, 0.0f);
            if (bg->mType == 5 || bg->mType == 6 || bg->mType == 7) {
                getObjBgCoin(bg, &anotherPos, flags);
            } else {
                moreFlags = BIT_FLAG(16);
                if (flags & BIT_FLAG(27) && bg->mFlags & BIT_FLAG(5)) {
                    moreFlags = BIT_FLAG(22);
                    bg->m_d8 |= BIT_FLAG(2);
                } else if (flags & BIT_FLAG(14) && bg->mFlags & BIT_FLAG(6)) {
                    moreFlags = BIT_FLAG(22);
                    bg->m_d8 |= BIT_FLAG(1);
                } else {
                    if (bg->mFlags & BIT_FLAG(9) && flags & BIT_FLAG(20)) {
                        moreFlags |= BIT_FLAG(23);
                        bg->m_d8 |= BIT_FLAG(5);
                    }
                    if (bg->mFlags & BIT_FLAG(7)) {
                        if (flags & BIT_FLAG(23)) {
                            moreFlags |= BIT_FLAG(22);
                            bg->m_d8 |= BIT_FLAG(3);
                        } else if (flags & BIT_FLAG(22)) {
                            moreFlags |= BIT_FLAG(23);
                            bg->m_d8 |= BIT_FLAG(5);
                        }
                    }
                    if (bg->mFlags & BIT_FLAG(8) && flags & (BIT_FLAG(22) | BIT_FLAG(23))) {
                        moreFlags |= BIT_FLAG(22);
                        bg->m_d8 |= BIT_FLAG(3);
                    }
                    if (getSakaType() != 0) {
                        moreFlags |= BIT_FLAG(14);
                    }
                    if (flags & BIT_FLAG(3) && bg->mType == 10) {
                        bg->m_d8 |= BIT_FLAG(4);
                    }
                    if (flags & BIT_FLAG(28) && moreFlags & BIT_FLAG(22)) {
                        moreFlags &= ~BIT_FLAG(16);
                    }
                    if (bg->checkRevisionState(flags)) {
                        if (bg->mFlags & BIT_FLAG(22)) {
                            moreFlags |= BIT_FLAG(17);
                        }
                        if (bg->mFlags & BIT_FLAG(2)) {
                            setFootAttr(1);
                        }
                        if (bg->mFlags & BIT_FLAG(3)) {
                            setFootAttr(1);
                            moreFlags |= BIT_FLAG(25);
                        }
                        if (bg->mFlags & BIT_FLAG(4)) {
                            setFootAttr(10);
                        }
                        if (oPos.y < hitPos.y - ofs.z) {
                            oPos.y = hitPos.y - ofs.z;
                        }
                    }
                }
                if (mpOwner != nullptr) {
                    setRideOnObjBg(bg, hitPos);
                }
                res |= moreFlags;
            }
            dActor_c *actor = getActor(hitPos.y);
            if (actor != nullptr) {
                if (bg->isType0() | bg->isType1() | bg->isType2()) {
                    if (bg->upperRevCheck(actor) && actor->useObjBgRevDirCheck(bg)) {
                        actor->mBgCollFlags |= BIT_FLAG(2);
                    }
                }
                if (bg->mpCallbackFoot != nullptr) {
                    bg->mpCallbackFoot(bg->mpActor, actor);
                }
            }
        }
    }
    if (res != 0) {
        if (oPos.y >= mpOwnerPos->y + 8.0f) {
            oPos.y = mpOwnerPos->y + 8.0f;
        }
        mpOwnerPos->x = oPos.x;
        mpOwnerPos->y = oPos.y;
    }
    return res;
}

void dBc_c::setWallSlidObjBg(dBg_ctr_c *bg, const mVec3_c &pos) {
    if (mPlayerFlags & BIT_FLAG(1) && bg != nullptr) {
        bg->setLinkWallSlidPlayer(this);
        m_3c.x = pos.x - bg->m_58.x;
        m_3c.y = pos.y - bg->m_58.y;
    }
}

u32 dBc_c::_checkObjHeadLoop(ulong flags, float x) {
    u32 res = _checkObjHead(flags, 0.0f);
    if (res == 0) {
        res = _checkObjHead(flags, dBg_c::m_bg_p->mLoopOffsetX);
    }
    if (res == 0) {
        res = _checkObjHead(flags, -dBg_c::m_bg_p->mLoopOffsetX);
    }
    return res;
}

bool dBc_c::checkHeadHitObjBg(dBg_ctr_c *ctr, float loopOffsX, mVec3_c &footLine, mVec3_c *ret) {
    if (ctr->m_c8 == 1) {
        mVec3_c center((footLine.x + footLine.y) / 2.0f, footLine.z, 0.0f);
        if (ctr->checkPointInRotObjBg(center, loopOffsX)) {
            float dx = ctr->m_58.x - center.x;
            float y = nw4r::math::FSqrt(ctr->getRadius() * ctr->getRadius() - dx * dx);
            s16 ang = cM::atan2s(dx, y);
            if (std::fabs((double) ang) < DEG_TO_ANGLE(70)) {
                mFlippedSlopeAngle = ang;
                ret->set(mpOwnerPos->x, ctr->m_58.y - y, mpOwnerPos->z);
                return true;
            }
        }
    } else {
        s16 rotation = *ctr->mRotation;
        if (rotation == 0) {
            if (
                footLine.z <= ctr->getTop() &&
                footLine.z > ctr->getBottom() &&
                footLine.x <= loopOffsX + ctr->getRight() &&
                footLine.y > loopOffsX + ctr->getLeft()
            ) {
                mFlippedSlopeAngle = 0;
                ret->set(mpOwnerPos->x, ctr->getBottom(), mpOwnerPos->z);
                return true;
            }
        } else {
            if (!ctr->fn_80080880(footLine.x, footLine.y, loopOffsX)) {
                return false;
            }
            int res = 0;
            mVec3_c pos(footLine.x, footLine.z, 0.0f);
            float x = footLine.x;
            do {
                pos.x = x;
                if (ctr->checkPointInRotObjBg(pos, loopOffsX)) {
                    static const int sc_point_data[] = { 1, 0, 3, 2 };
                    u8 rotIndex = (rotation >> 14) & 3;
                    mVec2_c corner = ctr->m_60[sc_point_data[rotIndex]];
                    mVec2_c edge;
                    s16 ang;
                    if (corner.x < pos.x) {
                        edge = ctr->m_60[sc_point_data[(rotIndex - 1) & 3]] - corner;
                        ang = abs(cM::atan2s(edge.x, -edge.y)) - 0x4000;
                    } else {
                        edge = ctr->m_60[sc_point_data[(rotIndex + 1) & 3]] - corner;
                        ang = -(abs(cM::atan2s(edge.x, -edge.y)) - 0x4000);
                    }
                    if (std::fabs((double) ang) < DEG_TO_ANGLE(70) && edge.x != 0.0f) {
                        edge.y = edge.y * std::fabs(pos.x - corner.x) / std::fabs(edge.x);
                        edge.y += corner.y;
                        if (!res || ret->y > edge.y) {
                            mFlippedSlopeAngle = ang;
                            ret->set(mpOwnerPos->x, edge.y, mpOwnerPos->z);
                            res = 1;
                        }
                    }
                }
            } while (!checkManyPoint(&x, footLine.y));
            return res;
        }
    }
    return false;
}

u32 dBc_c::_checkObjHead(ulong flags, float loopOffsX) {
    mVec3_c ofs;
    if (!getHeadOfs(&ofs)) {
        return 0;
    }
    u32 res = 0;
    u32 moreFlags;
    mVec3_c oPos = *mpOwnerPos;
    mVec3_c headLine(ofs.x + oPos.x, ofs.y + oPos.x, ofs.z + oPos.y); // [left, right, y]
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (!bg->fn_80080e40(this, flags, 2)) {
            continue;
        }
        mVec3_c anotherPos;
        mVec3_c hitPos;
        if (checkHeadHitObjBg(bg, loopOffsX, headLine, &hitPos)) {
            mVec2_c sum = (bg->m_60[0] + bg->m_60[2]) / 2.0f;
            anotherPos.set(sum.x + loopOffsX, sum.y, 0.0f);
            if (bg->mType == 5 || bg->mType == 6 || bg->mType == 7) {
                getObjBgCoin(bg, &anotherPos, flags);
            } else {
                m_c4 = 0;
                moreFlags = BIT_FLAG(29);
                if (bg->mFlags & BIT_FLAG(24)) {
                    m_c4 = 2;
                }
                if (bg->mFlags & BIT_FLAG(25)) {
                    m_c4 = 1;
                }
                if (flags & BIT_FLAG(27) && bg->mFlags & BIT_FLAG(5)) {
                    moreFlags = BIT_FLAG(30);
                    bg->m_d8 |= BIT_FLAG(2);
                } else if (flags & BIT_FLAG(14) && (bg->mFlags & BIT_FLAG(6) || bg->mFlags & BIT_FLAG(8))) {
                    moreFlags = BIT_FLAG(30);
                    bg->m_d8 |= BIT_FLAG(1);
                } else {
                    if (mpOwner != nullptr && (mpOwner->mSpeed.y > 0.0f || flags & BIT_FLAG(26))) {
                        if (bg->mFlags & BIT_FLAG(9) && flags & BIT_FLAG(20)) {
                            moreFlags |= BIT_FLAG(31);
                            bg->m_d8 |= BIT_FLAG(5);
                        }
                        if (bg->mFlags & BIT_FLAG(7)) {
                            if (flags & BIT_FLAG(23)) {
                                moreFlags |= BIT_FLAG(30);
                                bg->m_d8 |= BIT_FLAG(3);
                            } else if (flags & BIT_FLAG(22)) {
                                moreFlags |= BIT_FLAG(31);
                                bg->m_d8 |= BIT_FLAG(5);
                            }
                        }
                        if (bg->mFlags & BIT_FLAG(8) && flags & (BIT_FLAG(22) | BIT_FLAG(23))) {
                            moreFlags |= BIT_FLAG(30);
                            bg->m_d8 |= BIT_FLAG(3);
                        }
                        if (bg->mFlags & BIT_FLAG(10) && flags & BIT_FLAG(25)) {
                            moreFlags |= BIT_FLAG(8);
                            bg->m_d8 |= BIT_FLAG(3);
                        }
                    }
                    if (flags & BIT_FLAG(28) && moreFlags & BIT_FLAG(30)) {
                        moreFlags &= ~BIT_FLAG(26);
                    }
                    if (bg->checkRevisionState(flags)) {
                        oPos.y = hitPos.y - ofs.z;
                    }
                }
                if (mpOwner != nullptr) {
                    mpBgcSave[BC_SIDE_HEAD] = bg;
                }
                res |= moreFlags;
            }
            dActor_c *actor = getActor(hitPos.y);
            if (actor != nullptr) {
                if (bg->isType0() | bg->isType1() | bg->isType2()) {
                    if (bg->underRevCheck(actor) && actor->useObjBgRevDirCheck(bg)) {
                        actor->mBgCollFlags |= BIT_FLAG(3);
                    }
                }
                if (bg->mpCallbackHead != nullptr) {
                    bg->mpCallbackHead(bg->mpActor, actor);
                }
            }
        }
    }
    if (res != 0) {
        if (oPos.y <= mpOwnerPos->y - 8.0f) {
            oPos.y = mpOwnerPos->y - 8.0f;
        }
        mpOwnerPos->x = oPos.x;
        mpOwnerPos->y = oPos.y;
    }
    return res;
}

u32 dBc_c::_checkObjWallLoop(ulong flags, int dir, float x) {
    u32 res = _checkObjWall(flags, dir, 0.0f);
    if (res == 0) {
        res = _checkObjWall(flags, dir, dBg_c::m_bg_p->mLoopOffsetX);
    }
    if (res == 0) {
        res = _checkObjWall(flags, dir, -dBg_c::m_bg_p->mLoopOffsetX);
    }
    return res;
}

int dBc_c::checkWallHitObjBg(dBg_ctr_c *ctr, int dir, float loopOffsX, mVec3_c wallLine, mVec3_c *ret) {
    s16 rotation = *ctr->mRotation;
    if (ctr->m_c8 == 1 || rotation != 0) {
        if (mFlags & BIT_FLAG(16)) {
            if (mpBgcSave[BC_SIDE_FOOT] != nullptr) {
                if (mpBgcSave[BC_SIDE_FOOT] == ctr) {
                    return 0;
                }
                s8 e0 = ctr->m_e0;
                if (e0 != -1 && e0 == mpBgcSave[BC_SIDE_FOOT]->m_e0) {
                    sLib::chase(&wallLine.y, wallLine.z, 7.0f);
                }
            }
        } else {
            sLib::chase(&wallLine.y, wallLine.z, 7.0f);
        }
    }

    int res = 0;
    if (ctr->m_c8 == 1) {
        mVec3_c pos(wallLine.x, wallLine.y, 0.0f);
        float y = wallLine.y;
        do {
            pos.y = y;
            if (ctr->checkPointInRotObjBg(pos, loopOffsX)) {
                float dy = ctr->m_58.y - pos.y;
                float x = nw4r::math::FSqrt(ctr->getRadius() * ctr->getRadius() - dy * dy);
                if (dir == DIR_LR_L) {
                    x = x + ctr->m_58.x;
                } else {
                    x = ctr->m_58.x - x;
                }
                ret->set(dScStage_c::getLoopPosX(x), mpOwnerPos->y, mpOwnerPos->z);
                if (pos.y == wallLine.y) {
                    res |= BIT_FLAG(2);
                }
                if (pos.y == wallLine.z) {
                    res |= BIT_FLAG(1);
                }
                if (pos.y != wallLine.y && pos.y != wallLine.z) {
                    res |= BIT_FLAG(0);
                }
            }
        } while (!checkManyPoint(&y, wallLine.z));
    } else if (rotation == 0) {
        if (wallLine.x >= loopOffsX + ctr->getLeft() && wallLine.x <= loopOffsX + ctr->getRight()) {
            if (wallLine.z <= ctr->getTop() && wallLine.z >= ctr->getBottom()) {
                res |= BIT_FLAG(1);
            }
            if (wallLine.y <= ctr->getTop() && wallLine.y >= ctr->getBottom()) {
                res |= BIT_FLAG(2);
            }
            if (wallLine.z >= ctr->getTop() && wallLine.y <= ctr->getBottom()) {
                res = BIT_FLAG(0);
            }
        }
        float x;
        if (dir == DIR_LR_L) {
            x = ctr->getRight();
        } else {
            x = ctr->getLeft();
        }
        ret->set(dScStage_c::getLoopPosX(x), mpOwnerPos->y, mpOwnerPos->z);
        if ((res & 6) == 6) {
            res |= BIT_FLAG(3);
            setWallSlidObjBg(ctr, *ret);
        }
    } else {
        if (!ctr->fn_80080880(wallLine.x, wallLine.x, loopOffsX)) {
            return 0;
        }
        mVec3_c pos(wallLine.x, wallLine.y, 0.0f);
        float y = wallLine.y;
        do {
            pos.y = y;
            if (ctr->checkPointInRotObjBg(pos, loopOffsX)) {
                static const int sc_point_data[] = { 0, 3, 2, 1 };
                u8 rotIndex = (rotation >> 14) & 3;
                mVec2_c start;
                mVec2_c end;
                mVec2_c corner;
                if (dir == DIR_LR_R) {
                    corner = ctr->m_60[sc_point_data[rotIndex]];
                    if (corner.y < pos.y) {
                        start = corner;
                        end = ctr->m_60[sc_point_data[(rotIndex + 1) & 3]];
                    } else {
                        end = corner;
                        start = ctr->m_60[sc_point_data[(rotIndex - 1) & 3]];
                    }
                } else {
                    rotIndex = (rotIndex + 2) & 3;
                    corner = ctr->m_60[sc_point_data[rotIndex]];
                    if (corner.y < pos.y) {
                        end = corner;
                        start = ctr->m_60[sc_point_data[(rotIndex - 1) & 3]];
                    } else {
                        start = corner;
                        end = ctr->m_60[sc_point_data[(rotIndex + 1) & 3]];
                    }
                }
                mVec2_c edge = end - start;
                if (edge.y != 0.0f) {
                    s16 ang = nw4r::math::Atan2Idx(edge.x, -edge.y);
                    if (ang <= DEG_TO_ANGLE(20) || ang >= DEG_TO_ANGLE(180) - DEG_TO_ANGLE(20)) {
                        float x = edge.x * std::fabs(pos.y - start.y) / std::fabs(edge.y);
                        x += start.x;
                        if (
                            res == 0 ||
                            (dir == DIR_LR_R && ret->x > x) ||
                            (dir == DIR_LR_L && ret->x < x)
                        ) {
                            mAdjacentSlopeAngle = ang;
                            ret->set(dScStage_c::getLoopPosX(x), mpOwnerPos->y, mpOwnerPos->z);
                        }
                        if (pos.y == wallLine.y) {
                            res |= BIT_FLAG(2);
                        }
                        if (pos.y == wallLine.z) {
                            res |= BIT_FLAG(1);
                        }
                        if (pos.y != wallLine.y && pos.y != wallLine.z) {
                            res |= BIT_FLAG(0);
                        }
                        if (std::fabs((double) ang) <= DEG_TO_ANGLE(20) || std::fabs((double) ang) > DEG_TO_ANGLE(180) - DEG_TO_ANGLE(20)) {
                            res |= BIT_FLAG(3);
                            setWallSlidObjBg(ctr, *ret);
                        }
                    }
                }
            }
        } while (!checkManyPoint(&y, wallLine.z));
    }
    return res;
}

u32 dBc_c::_checkObjWall(ulong flags, int dir, float loopOffsX) {
    mVec3_c ofs;
    if (!getWallOfs(&ofs, dir)) {
        return 0;
    }
    u32 res = 0;
    u32 moreFlags;
    mVec3_c oPos = *mpOwnerPos;
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (!bg->fn_80080e40(this, flags, dir)) {
            continue;
        }
        mVec3_c wallLine(ofs.x + oPos.x, ofs.y + oPos.y, ofs.z + oPos.y); // [x, bottom, top]
        mVec3_c anotherPos;
        mVec3_c hitPos;
        int hit = checkWallHitObjBg(bg, dir, loopOffsX, wallLine, &hitPos);
        if (hit != 0) {
            moreFlags = 0;
            mVec2_c sum = (bg->m_60[0] + bg->m_60[2]) / 2.0f;
            anotherPos.set(sum.x + loopOffsX, sum.y, 0.0f);
            if (bg->mType == 5 || bg->mType == 6 || bg->mType == 7) {
                getObjBgCoin(bg, &anotherPos, flags);
            } else {
                moreFlags = BIT_FLAG(2) << dir;
                moreFlags |= BIT_FLAG(6) << dir;
                if (hit & BIT_FLAG(3)) {
                    moreFlags |= BIT_FLAG(4) << dir;
                }
                if (flags & BIT_FLAG(27) && bg->mFlags & BIT_FLAG(5)) {
                    moreFlags = BIT_FLAG(8);
                    bg->m_d8 |= BIT_FLAG(2);
                } else if (flags & BIT_FLAG(14) && bg->mFlags & BIT_FLAG(6)) {
                    moreFlags = BIT_FLAG(8);
                    bg->m_d8 |= BIT_FLAG(1);
                } else {
                    if (bg->mFlags & BIT_FLAG(9) && flags & BIT_FLAG(20)) {
                        moreFlags |= BIT_FLAG(9);
                        bg->m_d8 |= BIT_FLAG(5);
                    }
                    if (bg->mFlags & BIT_FLAG(8) && flags & (BIT_FLAG(22) | BIT_FLAG(23))) {
                        moreFlags |= BIT_FLAG(8);
                        bg->m_d8 |= BIT_FLAG(3);
                    }
                    if (bg->mFlags & BIT_FLAG(7)) {
                        if (flags & BIT_FLAG(23)) {
                            moreFlags |= BIT_FLAG(8);
                            bg->m_d8 |= BIT_FLAG(3);
                        } else if (flags & BIT_FLAG(22)) {
                            moreFlags |= BIT_FLAG(9);
                            bg->m_d8 |= BIT_FLAG(5);
                        }
                    }
                    if (bg->mFlags & BIT_FLAG(10) && flags & BIT_FLAG(25)) {
                        moreFlags |= BIT_FLAG(8);
                        bg->m_d8 |= BIT_FLAG(3);
                    }
                    moreFlags |= BIT_FLAG(0) << dir;
                    if (flags & BIT_FLAG(28) && moreFlags & BIT_FLAG(8)) {
                        moreFlags &= ~(BIT_FLAG(0) << dir);
                    }
                    if (bg->checkRevisionState(flags)) {
                        if (dir != DIR_LR_R) {
                            float shift = wallLine.x - (hitPos.x - 1.0f);
                            if (shift <= 0.0f) {
                                oPos.x -= shift;
                            }
                        } else {
                            float shift = wallLine.x - (hitPos.x + 0.9f);
                            if (shift >= 0.0f) {
                                oPos.x -= shift;
                            }
                        }
                    }
                    if (mRidePlrNo != -1) {
                        if (hit == BIT_FLAG(1)) {
                            moreFlags |= BIT_FLAG(11);
                        } else {
                            moreFlags |= BIT_FLAG(12);
                        }
                    }
                }
                if (mpOwner != nullptr) {
                    mpBgcSave[BC_SIDE_WALL] = bg;
                    mpBgcSaveLR[dir] = bg;
                }
            }
            res |= moreFlags;
            dActor_c *actor = mpOwner;
            if (mRidePlrNo != -1 && hit == BIT_FLAG(1)) {
                actor = daPyMng_c::getPlayer(mRidePlrNo);
            }
            if (actor != nullptr) {
                if (bg->isType0() | bg->isType1() | bg->isType2()) {
                    if (bg->sideRevCheck(actor, dir) && actor->useObjBgRevDirCheck(bg)) {
                        static int scRevDirWall[] = { dActor_c::COLL_WALL_R, dActor_c::COLL_WALL_L };
                        actor->mBgCollFlags |= scRevDirWall[dir & 1];
                    }
                }
                if (bg->mpCallbackWall != nullptr) {
                    bg->mpCallbackWall(bg->mpActor, actor, dir);
                }
            }
        }
    }
    if (res != 0) {
        float x = dScStage_c::getLoopPosX(mpOwnerPos->x);
        if (oPos.x >= x + 8.0f) {
            oPos.x = x + 8.0f;
        }
        if (oPos.x <= x - 8.0f) {
            oPos.x = x - 8.0f;
        }
        mpOwnerPos->x = oPos.x;
        mpOwnerPos->y = oPos.y;
    }
    return res;
}

bool dBc_c::getObjBgCoin(dBg_ctr_c *bg, mVec3_c *pos, ulong flags) {
    u32 f = 0;
    if (bg->mType == 6) {
        f = BIT_FLAG(1);
    }

    if (bg->mType == 7) {
        f = BIT_FLAG(2);
    }

    if (getBGCoin(2, f, flags, pos, 0)) {
        bg->m_d4 = 1;
        bg->m_d8 |= BIT_FLAG(0);
        return true;
    }

    return false;
}

void dBc_c::clearBgcSaveAll() {
    mpBgcSave[BC_SIDE_FOOT] = nullptr;
    mpBgcSave[BC_SIDE_HEAD] = nullptr;
    mpBgcSave[BC_SIDE_WALL] = nullptr;
    mpBgcSaveLR[0] = nullptr;
    mpBgcSaveLR[1] = nullptr;
}

void dBc_c::checkLink() {
    for (int i = 0; i < BC_SIDE_COUNT; i++) {
        mpLinkNext[i] = nullptr;
        if (i == BC_SIDE_WALL) {
            // Walls are linked separately below
            continue;
        }
        if (mpBgcSave[i] != nullptr && mpBgcSave[i]->mIsActive == 1) {
            mpLinkNext[i] = mpBgcSave[i]->mpLinkFirst[i];
            mpBgcSave[i]->mpLinkFirst[i] = this;
        }
    }

    mpLinkNextW[0] = nullptr;
    mpLinkBgcW[0] = nullptr;
    mpLinkNextW[1] = nullptr;
    mpLinkBgcW[1] = nullptr;
    dBg_ctr_c *bg;
    for (int i = 0; i < 2; i++) {
        bg = mpBgcSaveLR[i];
        if (bg != nullptr && bg->mIsActive == 1 && setLinkW(bg, bg->mpLinkFirst[BC_SIDE_WALL])) {
            bg->mpLinkFirst[BC_SIDE_WALL] = this;
        }
    }
    clearBgcSaveAll();
}

bool dBc_c::setLinkW(dBg_ctr_c *bgCtr, dBc_c *bc) {
    if (mpLinkBgcW[0] == bgCtr) {
        return false;
    }
    if (mpLinkBgcW[1] == bgCtr) {
        return false;
    }
    for (int i = 0; i < 2; i++) {
        if (mpLinkNextW[i] == nullptr) {
            mpLinkNextW[i] = bc;
            mpLinkBgcW[i] = bgCtr;
            return true;
        }
    }
    return false;
}

dBc_c *dBc_c::getLinkW(dBg_ctr_c *bgCtr) {
    for (int i = 0; i < 2; i++) {
        if (mpLinkBgcW[i] == bgCtr) {
            return mpLinkNextW[i];
        }
    }
    return nullptr;
}

dBc_c::WATER_TYPE_e dBc_c::checkWater(float x, float y, u8 layer, float *height) {
    gWaterType = WATER_CHECK_NONE;
    dScStage_c *stage = dScStage_c::getInstance();
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();
    if (
        stage->mCurrWorld == WORLD_8 && stage->mCurrCourse == STAGE_3 ||
        stage->mCurrWorld == WORLD_8 && stage->mCurrCourse == STAGE_CASTLE && stage->mCurrFile == 3
    ) {
        if (height != nullptr) {
            int waveIdx = (x - bgParam->xStart()) / 8.0f;
            if (waveIdx >= 0 && waveIdx < 0x50) {
                *height = dBg_c::m_bg_p->mWaveRelated[waveIdx];
                if (*height >= y) {
                    return WATER_CHECK_YOGAN;
                }
            }
        }
        return WATER_CHECK_NONE;
    }

    if (dBg_c::m_bg_p->mMoreFloats7[5] >= y) {
        if (height != nullptr) {
            *height = dBg_c::m_bg_p->mMoreFloats7[5];
        }
        return (dBc_c::WATER_TYPE_e) dBg_c::m_bg_p->m_8ffbc;
    }

    mVec2_c testPos(x, y);
    mVec2_c waterPos;
    float f;
    short s;
    int type = dWaterEntryMng_c::m_instance->WaterAriaCheck(&testPos, &waterPos, &f, &s, layer);
    if (type != -1) {
        testPos.y = f + 1.0f;
        while (dWaterEntryMng_c::m_instance->WaterAriaCheck(&testPos, nullptr, &f, nullptr, layer) == type) {
            testPos.y = f + 1.0f;
        };
        if (height != nullptr) {
            *height = f;
        }
        switch (type) {
            case 0:
                return WATER_CHECK_WATER;
            case 1:
                return WATER_CHECK_YOGAN;
            case 2:
                return WATER_CHECK_POISON;
            case 3:
            case 4:
            case 5:
                gWaterPos = waterPos;
                gWaterAngle = s;
                gWaterType = WATER_CHECK_WATER_BUBBLE;
                return WATER_CHECK_WATER_BUBBLE;
            default:
                break;
        }
    }

    if (getUnitType(x, y, layer) & BIT_FLAG(9)) {
        if (height != nullptr) {
            while (y < 0.0f) {
                y += 16.0f;
                if (!(getUnitType(x, y, layer) & BIT_FLAG(9))) {
                    break;
                }
            }
            *height = -toTile(y - 16.0f);
        }
        return WATER_CHECK_WATER;
    }

    return WATER_CHECK_NONE;
}

dBc_c::WATER_TYPE_e dBc_c::checkWaterFace(float x, float y, u8 layer, float *height) {
    gWaterType = WATER_CHECK_NONE;

    float waterHeight = y - 256.0f;
    WATER_TYPE_e waterType = WATER_CHECK_NONE;
    if (dBg_c::m_bg_p->m_8ffbc != 0 && waterHeight < dBg_c::m_bg_p->mMoreFloats7[5]) {
        waterHeight = dBg_c::m_bg_p->mMoreFloats7[5];
        waterType = (WATER_TYPE_e) dBg_c::m_bg_p->m_8ffbc;
    }

    mVec2_c testPos(x, y);
    mVec2_c waterPos;
    float areaHeight;
    short angle;
    while (testPos.y > waterHeight) {
        int areaType = dWaterEntryMng_c::m_instance->WaterAriaCheck(&testPos, &waterPos, &areaHeight, &angle, layer);
        if (areaType != -1) {
            bool cond1 = areaType == 3 || areaType == 4 || areaType == 5;
            if (cond1 || areaType == 0 || areaType == 1 || areaType == 2) {
                gWaterPos = waterPos;
                gWaterAngle = angle;
                gWaterType = WATER_CHECK_WATER_BUBBLE;
                waterType = WATER_CHECK_WATER_BUBBLE;
            }
            waterHeight = areaHeight;
            break;
        }
        testPos.y -= 16.0f;
    }

    while (y > waterHeight) {
        if (getUnitType(x, y, layer) & BIT_FLAG(9)) {
            waterType = WATER_CHECK_WATER;
            waterHeight = -toTile(y);
            break;
        }
        y -= 16.0f;
    }

    if (waterType != WATER_CHECK_NONE) {
        if (height != nullptr) {
            *height = waterHeight;
        }
        if (waterType != WATER_CHECK_WATER_BUBBLE) {
            gWaterType = WATER_CHECK_NONE;
        }
        return waterType;
    }
    return WATER_CHECK_NONE;
}

bool dBc_c::getAirWaterHitPos(mVec2_c *pos) {
    if (gWaterType == WATER_CHECK_WATER_BUBBLE) {
        pos->x = gWaterPos.x;
        pos->y = gWaterPos.y;
        return true;
    }
    return false;
}

bool dBc_c::getAirWaterHitAngle(short *angle) {
    if (gWaterType == WATER_CHECK_WATER_BUBBLE) {
        *angle = gWaterAngle;
        return true;
    }
    return false;
}

bool dBc_c::checkGround(const mVec3_c *pos, float *height, u8 p3, u8 p4, s8 p5) {
    return checkGroundAngle(pos, height, nullptr, p3, p4, p5, nullptr, 0);
}

bool dBc_c::checkGround(const mVec3_c *pos, float *height, int *p3, u8 p4, u8 p5, s8 p6) {
    return checkGroundAngle(pos, height, nullptr, p4, p5, p6, p3, 0);
}

bool dBc_c::checkGroundHalf(const mVec3_c *pos, float *height, u8 p3, u8 p4) {
    return checkGroundAngle(pos, height, nullptr, p3, p4, -1, nullptr, 1);
}

bool dBc_c::checkGroundAngle(const mVec3_c *pos, float *height, short *angle, u8 p4, u8 p5, s8 p6, int *p7, int p8) {
    float f;
    short ang = 0;
    int cond = false;

    mVec3_c posA = *pos;
    mVec3_c posB = *pos;
    posB.y -= 256.0f;

    short ang2 = 0;
    float fVar4 = 0.0f;
    int a = dRc_c::onepoint_rideCheck(&posA, &f, &ang, p4, p5, p6);
    if (a != 0) {
        ang2 = ang;
        fVar4 = f;
        posB.y = f;
        if (p7 != nullptr) {
            *p7 = 2;
        }
        cond = true;
    }
    if (p6 == -1) {
        posA.z = 0.0f;
        posB.z = 0.0f;
        nw4r::math::SEGMENT3 seg(posA, posB);
        if (checkObjBgVsLine(seg, &ang, p5, p4) != nullptr) {
            posB = seg.mEnd;
            fVar4 = seg.mEnd.y;
            ang2 = ang;
            if (p7 != nullptr) {
                *p7 = 1;
            }
            cond = true;
        }
    }
    float x = pos->x;
    float y = pos->y;
    float endY = posB.y;
    while (endY <= y) {
        u32 type = getUnitType(x, y, p4);
        u32 kind = getUnitKind(x, y, p4);
        u16 tileY = toTile(-y);
        float groundY;
        int smth = false;
        if (p8 == 1 && type & BIT_FLAG(15)) {
            smth = true;
        }

        if (p6 == -1 || p6 == (u8) (kind >> 16)) {
            if (type & BIT_FLAG(5)) {
                u32 kindSub = kind & 0xff;
                int currXTile = pos->x * 4096.0f;
                int base = l_saka_data[kind & 0xff][0] * 4096.0f;
                int comb = base + (currXTile & 0xFFFF) * l_saka_data[kind & 0xff][1];
                groundY = -(tileY + comb / 4096.0f);
                if (smth == 1 && pos->y < groundY - 4.0f) {
                    break;
                }
                fVar4 = groundY;
                ang2 = l_saka_angle[kindSub];
                if (p7 != nullptr) {
                    *p7 = 0;
                }
                cond = true;
                break;
            }
            if (type & 0x88899) {
                switch (checkHitMameBlock(x, y, p4)) {
                    case 0:
                        groundY = -toQuarterTile(-y);
                        if (smth == 1 && pos->y < groundY - 4.0f) {
                            break;
                        }
                        fVar4 = groundY;
                        ang2 = 0;
                        if (p7 != nullptr) {
                            *p7 = 0;
                        }
                        cond = true;
                        break;
                    case 2:
                        groundY = -tileY;
                        if (smth == 1 && pos->y < groundY - 4.0f) {
                            break;
                        }
                        fVar4 = groundY;
                        ang2 = 0;
                        if (p7 != nullptr) {
                            *p7 = 0;
                        }
                        cond = true;
                        break;
                    default:
                        break;
                }
                if (cond == TRUE) {
                    break;
                }
            }
        }

        y -= 8.0f;
    }
    if (cond) {
        if (height != nullptr) {
            *height = fVar4;
        }
        if (angle != nullptr) {
            *angle = ang2;
        }
        return true;
    } else {
        return false;
    }
}

bool dBc_c::checkTenjou(const mVec3_c *pos, float *height, u8 layer, u8 amiLayer) {
    mVec3_c start = *pos;
    mVec3_c end = *pos;
    end.y += 256.0f;
    if (end.y >= 0.0f) {
        end.y = 0.0f;
    }
    start.z = 0.0f;
    end.z = 0.0f;

    float ceilingY = 0.0f;
    BOOL cond = FALSE;
    nw4r::math::SEGMENT3 seg(start, end);
    if (checkObjBgVsLine(seg, nullptr, amiLayer, layer) != nullptr) {
        cond = TRUE;
        ceilingY = seg.mEnd.y;
        end = seg.mEnd;
    }

    float currX = pos->x;
    float currY = pos->y;
    float endY = end.y;

    while (endY >= currY) {
        u32 type = getUnitType(currX, currY, layer);
        u32 kind = getUnitKind(currX, currY, layer);
        u16 tileY = toTile(-currY);
        if (type & 0x40) {
            u32 subKind = kind & 0xff;
            int currYTile = pos->y * 4096.0f;
            int base = l_head_saka_data[subKind][0] * 4096.0f;
            int comb = base + (currYTile & 0xFFFF) * l_head_saka_data[subKind][1];
            ceilingY = -(tileY + comb / 4096.0f);
            cond = TRUE;
            break;
        }
        if (type & 0x4899) {
            switch (checkHitMameBlock(currX, currY, layer)) {
                case 0:
                    ceilingY = -(toQuarterTile(-currY) + 8);
                    cond = TRUE;
                    break;
                case 2:
                    ceilingY = -(tileY + 16);
                    cond = TRUE;
                    break;
                default:
                    break;
            }
            if (cond == TRUE) {
                break;
            }
        }
        currY += 8.0f;
    }
    if (cond) {
        if (ceilingY < start.y) {
            ceilingY = start.y;
        }
        if (height != nullptr) {
            *height = ceilingY;
        }
        return true;
    }
    return false;
}

BOOL dBc_c::checkWall(const mVec3_c *wallPointA, const mVec3_c *wallPointB, float *hitX, u8 layer, u8 amiLayer, dActor_c **hitActor) {
    mVec3_c start = *wallPointA;
    mVec3_c end = *wallPointB;
    start.z = 0.0f;
    end.z = 0.0f;

    float wallX = 0.0f;
    dActor_c *actor = nullptr;
    bool cond = false;
    nw4r::math::SEGMENT3 seg(start, end);
    dActor_c *objBgActor = checkObjBgVsLine(seg, nullptr, amiLayer, layer);
    if (objBgActor != nullptr) {
        cond = true;
        actor = objBgActor;
        wallX = seg.mEnd.x;
        end = seg.mEnd;
        if (start == end) {
            if (hitX != nullptr) {
                *hitX = wallX;
            }
            if (hitActor != nullptr) {
                *hitActor = actor;
            }
            return TRUE;
        }
    }

    float slope = std::fabs((end.y - start.y) / (end.x - start.x));
    float currX = start.x;
    float currY = start.y;
    float endX = end.x;

    s16 tileX, tileY, quarterTileX, quarterTileY;
    tileX = quarterTileX = dBg_c::m_bg_p->getMaxLeftPos();
    tileY = quarterTileY = dBg_c::m_bg_p->getD();

    while (currX != endX) {
        sLib::chase(&currX, endX, 1.0f);
        if (quarterTileX != toQuarterTileIdx(currX) || quarterTileY != toQuarterTileIdx(currY)) {
            quarterTileX = toQuarterTileIdx(currX);
            quarterTileY = toQuarterTileIdx(currY);
            switch (checkHitMameBlock(currX, currY, layer)) {
                case 0:
                    if (hitX != nullptr) {
                        *hitX = currX;
                    }
                    return TRUE;
                case 2: {
                    if (tileX != toTileIdx(currX) || tileY != toTileIdx(currY)) {
                        tileX = toTileIdx(currX);
                        tileY = toTileIdx(currY);
                        u32 type = getUnitType(currX, currY, layer);
                        u32 kind = getUnitKind(currX, currY, layer);
                        if (type & 0x819) {
                            if (hitX != nullptr) {
                                *hitX = currX;
                            }
                            return TRUE;
                        }
                        if (type & 0x60) {
                            const float *sakaData = l_saka_data[kind & 0xff];
                            float saka = sakaData[1];
                            if (type & 0x40) {
                                sakaData = l_head_saka_data[kind & 0xff];
                                saka = -sakaData[1];
                            }
                            if (saka * (end.x - start.x) < 0.0f) {
                                float ty = toTile(-wallPointA->y);
                                s16 tx = toTile(currX);
                                mVec3_c base(tx, -(ty + sakaData[0]), end.z);

                                nw4r::math::SEGMENT3 seg2(
                                    mVec3_c(base.x, base.y, base.z),
                                    mVec3_c(base.x + 16.0f, base.y - sakaData[1] * 16.0f, base.z)
                                );
                                float t;
                                float dist = nw4r::math::DistSqSegment3ToSegment3(&seg, &seg2, &t, nullptr);
                                if (0.1f > dist) {
                                    if (hitX != nullptr) {
                                        mVec3_c diff = end - start;
                                        *hitX = start.x + diff.x * t;
                                    }
                                    return TRUE;
                                }
                            }
                        }
                    }
                }
                default:
                    break;
            }
        }
        currY += slope;
    }
    if (cond) {
        if (hitX != nullptr) {
            *hitX = wallX;
        }
        if (hitActor != nullptr) {
            *hitActor = actor;
        }
        return TRUE;
    }
    return FALSE;
}

int dBc_c::checkWaterDepth(float x, float y, u8 layer, u8 amiLayer, float *depth) {
    mVec3_c pos(x, y, 1500.0f);
    float height;
    if (!checkGround(&pos, &height, layer, amiLayer, -1)) {
        height = dBg_c::m_bg_p->getDownLimit() - 80.0f;
    }
    float waterHeight = y - height;
    if (depth != nullptr) {
        *depth = waterHeight;
    }
    if (waterHeight <= 0.0f) {
        return 0;
    } else if (waterHeight > 0.0f && waterHeight <= 8.0f) {
        return 1;
    } else if (waterHeight > 8.0f && waterHeight <= 32.0f) {
        return 2;
    } else {
        return 3;
    }
}

bool dBc_c::checkObjBg(float x, float y, u8 amiLayer, u8 layer) {
    mVec3_c pos(x, y, 0.0f);
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (
            amiLayer & bg->mAmiLine &&
            layer == bg->mLayer &&
            bg->m_d4 == 0 &&
            bg->mType != 5 && bg->mType != 6 && bg->mType != 7 && bg->mType != 8 && bg->mType != 9 &&
            bg->checkPointInRotObjBg(pos, 0.0f)
        ) {
            return true;
        }
    }
    return false;
}

dActor_c *dBc_c::checkObjBgVsLine(nw4r::math::SEGMENT3 &seg, short *angle, u8 amiLayer, u8 layer) {
    dActor_c *hitActor = nullptr;
    mVec3_c start = seg.mStart;
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (
            amiLayer & bg->mAmiLine &&
            layer == bg->mLayer &&
            bg->m_d4 == 0 &&
            bg->mType != 5 && bg->mType != 6 && bg->mType != 7 && bg->mType != 8 && bg->mType != 9 &&
            bg->checkLineInRotObjBg(seg, angle, 1)
        ) {
            if (bg->checkPointInRotObjBg(start, 0.0f)) {
                seg.mEnd = seg.mStart;
            }
            hitActor = bg->mpActor;
        }
    }
    return hitActor;
}

bool dBc_c::checkWireNet(float x, float y, u8 layer) {
    mVec3_c pos(x, y, 0.0f);
    u32 type = getUnitType(pos.x, pos.y, layer);
    u32 kind = getUnitKind(pos.x, pos.y, layer);
    if (type & BIT_FLAG(10) && kind >= 2) {
        return true;
    }
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (
            layer == bg->mLayer &&
            bg->m_d4 == 0 &&
            bg->mType == 8 &&
            bg->checkPointInRotObjBg(pos, 0.0f) &&
            bg->mpActor != nullptr
        ) {
            return true;
        }
    }
    return false;
}

void dBc_c::checkBombBreak(mVec2_c p1, mVec2_c p2) {
    do {
        float x = p1.x;
        do {
            checkBreakUnit(0x9000000, 2, x, p1.y, mLayer, -1, 3);
        } while (!checkManyPoint(&x, p2.x));
    } while (!checkManyPoint(&p1.y, p2.y));

    nw4r::math::SEGMENT3 segments[4];
    BOOL needFullCheck = TRUE;
    if (p1.x == p2.x || p1.y == p2.y) {
        needFullCheck = FALSE;
    }
    if (needFullCheck == TRUE) {
        mVec3_c vecs[4];
        vecs[0].set(p1.x, p1.y, 0.0f);
        vecs[1].set(p1.x, p2.y, 0.0f);
        vecs[2].set(p2.x, p2.y, 0.0f);
        vecs[3].set(p2.x, p1.y, 0.0f);
        for (int i = 0; i < 4; i++) {
            segments[i].mStart = vecs[i];
            segments[i].mEnd = vecs[(i + 1) & 3];
        }
    } else {
        segments[0].mStart = mVec3_c(p1.x, p1.y, 0.0f);
        segments[0].mEnd = mVec3_c(p2.x, p2.y, 0.0f);
    }

    bool isBreak;
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        if (
            mAmiLine & bg->mAmiLine &&
            mLayer == bg->mLayer &&
            bg->m_d4 == 0 &&
            bg->mpActor != nullptr
        ) {
            isBreak = false;
            if (needFullCheck == TRUE) {
                for (int i = 0; i < 4; i++) {
                    if (bg->checkLineInRotObjBg(segments[i], nullptr, 0)) {
                        isBreak = true;
                        break;
                    }
                }
            } else {
                if (bg->checkLineInRotObjBg(segments[0], nullptr, 0)) {
                    isBreak = true;
                }
            }
            if (isBreak && bg->mFlags & BIT_FLAG(5)) {
                bg->m_d8 |= BIT_FLAG(2);
                if (bg->mpCallbackFoot != nullptr) {
                    bg->mpCallbackFoot(bg->mpActor, mpOwner);
                }
            }
        }
    }
}
