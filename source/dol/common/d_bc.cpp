#include <game/common/d_bc.hpp>
#include <game/common/d_bg.hpp>
#include <game/common/d_actor/d_actor.hpp>
#include <game/common/d_actor/d_a_player_manager.hpp>
#include <game/common/d_block_manager.hpp>
#include <game/common/d_effectmanager.hpp>
#include <game/common/d_next.hpp>
#include <game/bases/d_s_stage.hpp>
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
    DEG_TO_ANGLE(45),
    -DEG_TO_ANGLE(45), // 1/1 slope
    DEG_TO_ANGLE(26.6),
    DEG_TO_ANGLE(26.6), // 1/2 slope
    -DEG_TO_ANGLE(26.6),
    -DEG_TO_ANGLE(26.6), // 1/2 slope
    DEG_TO_ANGLE(63.404),
    DEG_TO_ANGLE(63.404), // 2/1 slope
    -DEG_TO_ANGLE(63.404),
    -DEG_TO_ANGLE(63.404), // 2/1 slope
    0, // no slope
    DEG_TO_ANGLE(14.036),
    DEG_TO_ANGLE(14.036), // 1/4 slope
    DEG_TO_ANGLE(14.036),
    DEG_TO_ANGLE(14.036), // 1/4 slope
    -DEG_TO_ANGLE(14.036),
    -DEG_TO_ANGLE(14.036), // 1/4 slope
    -DEG_TO_ANGLE(14.036),
    -DEG_TO_ANGLE(14.036), // 1/4 slope

};

const s16 l_head_saka_angle[] = {
    -DEG_TO_ANGLE(45),
    DEG_TO_ANGLE(45), // 1/1 slope
    -DEG_TO_ANGLE(26.6),
    -DEG_TO_ANGLE(26.6), // 1/2 slope
    DEG_TO_ANGLE(26.6),
    DEG_TO_ANGLE(26.6), // 1/2 slope
    -DEG_TO_ANGLE(63.404),
    -DEG_TO_ANGLE(63.404), // 2/1 slope
    DEG_TO_ANGLE(63.404),
    DEG_TO_ANGLE(63.404), // 2/1 slope
    0, // no slope
    -DEG_TO_ANGLE(14.036),
    -DEG_TO_ANGLE(14.036), // 1/4 slope
    -DEG_TO_ANGLE(14.036),
    -DEG_TO_ANGLE(14.036), // 1/4 slope
    DEG_TO_ANGLE(14.036),
    DEG_TO_ANGLE(14.036), // 1/4 slope
    DEG_TO_ANGLE(14.036),
    DEG_TO_ANGLE(14.036), // 1/4 slope
};

dBc_c::checkObjFootFunc dBc_c::checkObjFoot;
dBc_c::checkObjHeadFunc dBc_c::checkObjHead;
dBc_c::checkObjWallFunc dBc_c::checkObjWall;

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
    mpSensorFoot = (sBcSensorIf_c *) sensorFoot;
    mpSensorHead = (sBcSensorIf_c *) sensorHead;
    mpSensorWall = (sBcSensorIf_c *) sensorWall;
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

bool dBc_c::isBGCoin(u32 flags) {
    return (flags >> 1) & 1;
}

bool dBc_c::getBGCoin(u32 flags, u32 p2, u32 p3, mVec3_c *pos, int p5) {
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
            mVec3_c p(toTile(pos->x) + 8.0f, toTile(pos->y) - 8.0f, 0.0f);
            dAudio::SoundEffectID_t(SE_OBJ_GET_COIN).playMapSound(p, dAudio::getRemotePlayer(plrNo));

            if (p5) {
                int x = toTileInt(pos->x);
                int y = toTileInt(-pos->y);
                dBg_c::m_bg_p->BgUnitChange(x, y, mLayer, 0);
            }
            return true;
        }
        if (p3 & 0x20000) {
            if ((p2 & 0xff) == 2) {
                return true;
            }
            dBlockMng_c::BlockInfo_t info;
            info.mX = (int) pos->x & 0xfff0;
            info.mY = (int) -pos->y & 0xfff0;
            info.m_08 = (u8) (p2 & 0xff);
            info.m_09 = plrNo;
            dBlockMng_c::m_instance->fn_80088b30(info);
            return true;
        }
    }
    return false;
}

bool dBc_c::setWakuCoinAppear(u32 p1, u32 p2, u32 p3, mVec3_c *pos) {
    if (p1 == false) {
        u8 a = p2 & 0xff;
        if ((a == 40 || a == 41 || a == 42) && p3 & 0x80000) {
            dBg_c::m_bg_p->EntryWakuCoin(a, (s16) pos->x & 0xfff0, (s16) -pos->y & 0xfff0, mLayer);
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
    u32 k = dBc_c::getUnitKind(x, y, mLayer);
    u32 a = k & 0xff;
    bool smth = false;
    if (t & 0x1000) {
        if (a < 3) {
            if (a == kind && (a == 2 || a == 3 || a == 1 && mOwnerPosDelta.x < 0.0f || a == 0 && mOwnerPosDelta.x > 0.0f)) {
                smth = true;
            }
        } else if (a == 4 || a == 5 || a == 6) {
            float tmpx = x - mpOwnerPos->x;
            float tx = toTile(x) + 8.0f;
            float ty = std::fmodf(-y, 2.75f);
            float shift = 0.0f;
            switch (a) {
                case 4:
                    shift = (16.0f - ty) / 4.0f;
                    break;
                case 5:
                    shift = (16.0f - ty) / 4.0f + 2.0f;
                    break;
                case 6:
                    shift = (16.0f - ty) / 4.0f;
                    break;
                default:
                    break;
            }
            if (nw4r::math::FAbs(tx - mpOwnerPos->x) < nw4r::math::FAbs(tmpx) + shift - 1.0f) {
                if (tmpx < 0.0f) {
                    if (ty >= tx - shift) {
                        smth = true;
                    }
                } else {
                    if (ty <= tx + shift) {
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

bool dBc_c::_checkBreakUnit(u32 p1, u8 p2, float x, float y) {
    s8 plrNo = getPlrNo(y);
    return checkBreakUnit(p1, p2, x, y, mLayer, plrNo, getActorKind());
}

bool dBc_c::checkBreakUnit(u32 p1, u8 p2, float x, float y, u8 layer, s8 plrNo, u8 actorKind) {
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

    dBlockMng_c::BlockInfo2_t info;
    info.mX = toTileInt(x);
    info.mY = -toTileInt(-y);
    info.m_08 = kind;
    info.m_0c = v;
    info.m_10 = p2;
    info.m_11 = plrNo;
    info.m_12 = actorKind;
    dBlockMng_c::m_instance->fn_80088970(info);
    return true;
}

bool dBc_c::setHatenaBlockHit(u32 p1, u8 p2, float x, float y) {
    s8 plrNo = getPlrNo(y);
    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);

    if (type & 4) {
        if (p2 != 2 && (type & 0x2000)) {
            return false;
        }

        if (p1 & 0x100000) {
            dBlockMng_c::BlockInfo3_t info;
            info.mX = toTileInt(x);
            info.mY = -toTileInt(-y);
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

u32 dBc_c::setBreakBlockHit(u32 p1, u8 p2, float x, float y) {
    s8 plrNo = getPlrNo(y);
    u32 type = getUnitType(x, y, mLayer);
    u32 kind = getUnitKind(x, y, mLayer);

    static const u32 resStuff[] = { 0x200, 0x200, 0x80000000, 0x800000 };
    static const u32 resStuff2[] = { 0x100, 0x100, 0x40000000, 0x400000 };

    int tx = toTileInt(x);
    int ty = toTileInt(-y);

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
            res = resStuff2[p2 & 0b11];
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
    int footSensorFlags = mpSensorFoot->mFlags;
    u32 res = _checkFootSaka(footSensorFlags);
    if (!(res & (FLAG_13 | FLAG_14))) {
        mSlopeType = SAKA_NONE;
        mSlopeAngle = l_saka_angle[mSlopeType];
        m_e2 = 2;
        switch (footSensorFlags & 1) {
            case SENSOR_IS_ONE: {
                res = _checkFootOne(mpSensorFoot->asOne(), footSensorFlags);
                break;
            }
            case SENSOR_IS_MANY:
                res = _checkFootMany(mpSensorFoot->asMany(), footSensorFlags);
                break;
        }
    }

    if (!(footSensorFlags & BIT_FLAG(2))) {
        u32 checkRes = (this->*checkObjFoot)(footSensorFlags, 0.0f);
        if (checkRes != 0) {
            res &= 0xffe01fff;
            res |= checkRes;
        }
    }

    if (m_e0 & BIT_FLAG(7)) {
        m_e0 &= ~(BIT_FLAG(2) | BIT_FLAG(7));
    }

    if (res & FLAG_16) {
        if (mFootUnitType != 1 || (footSensorFlags & BIT_FLAG(4))) {
            mIceSpeedParam = 1.0f;
        } else if (footSensorFlags & BIT_FLAG(5)) {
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

u32 dBc_c::_checkFootOne(sBcOne *sensor, u32 p) {
    mVec2_c v(sensor->mX / 4096.0f, sensor->mY / 4096.0f);
    u32 res = _checkFoot(v.x, v.y, p) & 0xff7fffff;
    gUnitX = 0xffff;
    gUnitY = 0xffff;
    u32 res2 = _checkFootBlock(v.x, v.y, p);
    return res | res2;
}

u32 dBc_c::_checkFootMany(sBcMany *sensor, u32 p) {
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
    gUnitX = 0xffff;
    gUnitY = 0xffff;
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

u32 dBc_c::_checkFoot(float x, float y, u32 sensorFlags) {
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

    if (_checkBreakUnit(type, 3, footX, footY)) {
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

        smth = false;
        u32 uVar13 = 0b1111;
        switch (checkHitMameBlock(footX, footY, mLayer)) {
            case 0:
                uVar13 = 0b111;
                smth = true;
                break;
            case 2:
                uVar13 = 0b1111;
                smth = true;
                break;
        }
        if (type & mask2 && ((kind >> 16) & 0xff) != 3) {
            int ty = toTile(-y);
            float tmp = -(mpOwnerPos->y + y);
            if (tmp > ty + 1.0f && !(mFlags & 0x200000 && mFlags & 0x4000 && mFlags & 0x20000000)) {
                smth = false;
            }
        }
        if (smth) {
            if (type & 0x2000000 && !mGrounded) {
                u32 newX = toTileU(footX);
                u32 tmp = (int) -footY & ~0xf;
                u16 newY = toTileU(tmp - 0.1f);
                u32 type = _getUnitType(newX, newY, mLayer);
                u32 kind = _getUnitKind(newX, newY, mLayer);
                if (type & 0x20 && (kind & 0xff) != 10 && ((kind >> 16) & 0xff) != 10) {
                    return FLAG_NONE;
                }
            }
            if (type & mask2) {
                res |= FLAG_21;
            }
            if (_checkFootAttr2(kind) && !(sensorFlags & BIT_FLAG(31))) {
                u16 tmp = (((int) -y) & ~uVar13);
                float shiftY = -(tmp - -y);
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

u32 dBc_c::_checkFootBlock(float x, float y, u32 sensorFlags) {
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
        mVec2_c pos(ix & ~0xf, iy & ~0xf);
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

int dBc_c::_checkFootSakaType(float x, float y, u32 *type, u32 *kind) {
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

u32 dBc_c::_checkFootSaka(u32 sensorFlags) {
    mGrounded = false;
    u32 uVar13 = mFlags & 0x6000;
    float yOffset;
    switch (mpSensorFoot->mFlags & SENSOR_TYPE_MASK) {
        case SENSOR_IS_ONE:
            yOffset = mpSensorFoot->asOne()->mY / 4096.0f;
            break;
        case SENSOR_IS_MANY:
            yOffset = mpSensorFoot->asMany()->mOffset / 4096.0f;
            break;
    }
    u32 type;
    u32 kind;
    float x = mpOwnerPos->x;
    float y = -(mpOwnerPos->y + yOffset);
    int sakaType = _checkFootSakaType(x, y, &type, &kind);
    bool bVar9 = false;
    u32 type2 = 0;
    u32 kind2 = 0;
    float y2;
    if (sakaType == 0) {
        u32 iy = (int) y & ~0xf;
        y2 = iy + 16;
        _checkFootSakaType(x, y2, &type2, &kind2);
        if ((type2 & 0x8899) && (mFlags & 0x4000) && !(sensorFlags & 0x10000) && m_e2 == 1) {
            float shift = std::fmodf(y, 2.75f) - 16.0f;
            if (shift > -2.0f) {
                mpOwnerPos->y += shift;
            }
        }
    } else if (sakaType == 1 || sakaType == 3) {
        u32 iy = (int) y & ~0xf;
        y2 = iy - 0.1f;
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
    float ym = std::fmod(x, 2.75f);
    u32 ty = toTileInt2(y);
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

u32 dBc_c::_checkSakaFly(u32 subkind, u32 sensorFlags) {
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
    if (!(mpSensorFoot->mFlags & BIT_FLAG(12)) && mpOwnerSpeed->y <= 0.0f) {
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

u32 dBc_c::checkHead(u32 flags) {
    if (mpSensorHead == nullptr) {
        return FLAG_NONE;
    }

    gUnitX = 0xffff;
    gUnitY = 0xffff;

    u32 res = 0;
    mHeadPrevUnitType = mHeadUnitType;
    mHeadUnitType = 0x10;
    mHeadAttr = 0;
    m_e0 &= ~BIT_FLAG(3);

    if (mpSensorHead != nullptr) {
        int sensorFlags = mpSensorHead->mFlags;
        if (flags & 0x1fe000) {
            if ((flags & 0x20000)) {
                sensorFlags |= 0x80000000;
            } else if (flags & 0x10000) {
                sensorFlags |= 0x20000000;
            } else {
                u32 tmp = sensorFlags | 0x80000000;
                if ((flags & 0x8000) != 0) {
                    tmp = sensorFlags | 0x40000000;
                }
                sensorFlags = tmp;
            }
        }

        res = _checkHeadSaka(sensorFlags);
        if (res == 0) {
            mFlippedSlopeType = SAKA_NONE;
            mFlippedSlopeAngle = l_saka_angle[mFlippedSlopeType];
            switch (sensorFlags & SENSOR_TYPE_MASK) {
                case SENSOR_IS_ONE:
                    res = _checkHeadOne(mpSensorHead->asOne(), sensorFlags);
                    break;
                case SENSOR_IS_MANY:
                    res = _checkHeadMany(mpSensorHead->asMany(), sensorFlags);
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


u32 dBc_c::_checkHeadOne(sBcOne *sensor, u32 p) {
    mVec2_c v(mpOwnerPos->x + sensor->mX / 4096.0f, mpOwnerPos->y + sensor->mY / 4096.0f);
    u32 res = _checkHead(v.x, v.y, p) & 0x7fffffff;
    gUnitX = 0xffff;
    gUnitY = 0xffff;
    res |= _checkHeadBlock(v.x, v.y, p);
    _checkHeadRev(res, v.y, p);
    return res;
}

u32 dBc_c::_checkHeadMany(sBcMany *sensor, u32 p) {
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
    gUnitX = 0xffff;
    gUnitY = 0xffff;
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

u32 dBc_c::_checkHead(float x, float y, u32 sensorFlags) {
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

u32 dBc_c::_checkHeadBlock(float x, float y, u32 sensorFlags) {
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

void dBc_c::_checkHeadRev(u32 flags, float y, u32 sensorFlags) {
    if (sensorFlags & BIT_FLAG(31)) {
        return;
    }

    if (flags & 0x14000000) {
        int mask = 0xf;
        if (flags & 0x10000000) {
            mask = 0x7;
        }
        float shift = ((s16) y & ~mask) + 0.1f - y;
        if (shift < 0.0f) {
            mpOwnerPos->y += shift;
        }
    }
}

u32 dBc_c::_checkHeadSaka(u32 sensorFlags) {
    float yOffset;
    long flags = mpSensorHead->mFlags;
    switch (flags & SENSOR_TYPE_MASK) {
        case SENSOR_IS_ONE:
            yOffset = (mpSensorHead->asOne())->mY / 4096.0f;
            break;
        case SENSOR_IS_MANY:
            yOffset = (mpSensorHead->asMany())->mOffset / 4096.0f;
            break;
    }
    float x = mpOwnerPos->x;
    float y = mpOwnerPos->y + yOffset;
    u32 type = getUnitType(x, y, mLayer);
    if (type & 1) {
        u16 iy = ((int) -y & 0xfff0) + 16;
        u32 type2 = _getUnitType(x, iy, mLayer);
        if (type2 & 0x40) {
            y = -(s16) iy;
            type = type2;
        }
    }

    if (type & 0x40) {
        u32 kind = getUnitKind(x, y, mLayer);
        u8 kindSub = kind & 0xff;
        float ym = std::fmod(x, 2.75f);
        float ty = (int) (y / 16.0f) * 16.0f;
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

u32 dBc_c::checkWallCommon(int dir, int sensorFlags) {
    if (mpSensorWall == nullptr) {
        return FLAG_NONE;
    }

    int flags = mpSensorWall->mFlags | sensorFlags;
    mWallPrevUnitType[dir] = mWallAttr[dir];
    mWallUnitType[dir] = 0x10;
    mWallAttr[dir] = 0;
    mAdjacentSlopeAngle = 0;
    u32 res = 0;
    switch (flags & SENSOR_TYPE_MASK) {
        case SENSOR_IS_ONE:
            res = _checkWallOne((mpSensorWall->asOne()), dir, flags);
            break;
        case SENSOR_IS_MANY:
            res = _checkWallMany((mpSensorWall->asMany()), dir, flags);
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

u32 dBc_c::_checkWallOne(sBcOne *sensor, int dir, u32 p) {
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

u32 dBc_c::_checkWallMany(sBcMany *sensor, int dir, u32 p) {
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
    nw4r::math::SEGMENT3 seg1(
        mVec3_c(mpOwnerPos->x, y, 0.0f),
        mVec3_c(x, y, 0.0f)
    );
    while (currX != x) {
        u32 type = getUnitType(currX, y, mLayer);
        u32 kind = getUnitKind(currX, y, mLayer);
        if (type & 0x60) {
            kind &= 0xff;
            const float *sakaData = l_saka_data[kind];
            float saka = l_saka_data[kind][1];
            if (type & 0x40) {
                sakaData = l_head_saka_data[kind];
                saka = -l_head_saka_data[kind][1];
            }
            if (saka * (seg1.mEnd.x - seg1.mStart.x) < 0.0f) {
                int tx = toTileInt(currX);
                int ty = toTileInt(-y);
                mVec3_c base(tx, -(ty + sakaData[0]), 0.0f);
                nw4r::math::SEGMENT3 seg2(
                    mVec3_c(
                        base.x,
                        base.y,
                        0.0f
                    ),
                    mVec3_c(
                        base.x + 16.0f,
                        base.y - sakaData[1] * 16.0f,
                        0.0f
                    )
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

u32 dBc_c::_checkWall(float x, float y, u32 flags, int dir) {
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
    if (res & 0x819) {
        bool hit = false;
        u32 tmpFlags = 0;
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
            u32 flags2 = (u16) tmpFlags << 12;
            int tmp1 = (int) (x * 4096.0f);
            int tmp2 = (u16) (mpOwnerPos->x * 4096.0f);
            int moreFlags;
            if (flags) {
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
                moreFlags = -(flags2 & tmp1);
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

            int sum = tmp2 + moreFlags;
            if (moreFlags != 0 && !(flags & BIT_FLAG(31))) {
                mpOwnerPos->x = sum / 4096.0f;
            }

            u32 copy = res;
            if (moreFlags != 0) {
                copy = res | 1;
                if (flags != 0) {
                    copy = res | 2;
                }
                res = copy;
            }

            u32 copy2 = res | 4;
            if (flags != 0) {
                copy2 = res | 8;
            }
            res = copy2;

            u32 copy3 = res;
            if (mRidePlrNo != -1) {
                int ridePlrNo = mRidePlrNo;
                int actualPlrNo = getPlrNo(y);
                copy3 = res | BIT_FLAG(12);
                if (actualPlrNo == ridePlrNo) {
                    copy3 = res | BIT_FLAG(11);
                }
            }
            res = copy3;

            _checkWallAttr(kind, dir);
        }
    }

    static const int scDamageUnit[] = { 0, 1 };
    setBgDamageFlag(scDamageUnit[dir], x, y);

    return res;
}

bool dBc_c::_isDifferentPos(float x, float y) {
    u32 tx = toTileU(x);
    u32 ty = toTileU(-y);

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

int dBc_c::setFootAttr(u8 attr) {
    mFootUnitType = attr;
    mFootAttr = attr << 16;
    return attr == 3 ? 0 : -1;
}

bool dBc_c::_checkFootAttr2(u32 data) {
    u8 attr = data >> 16;
    if (attr == 7) {
        data &= ~0x00ff0000;
    }
    return _checkFootAttr(data);
}

static const int l_attrTable[] = {
    2, 1, 1, 1, 0,
    0, 0, 1, 1, 0,
    1, 1, 1, 1,
    1, 1, 3, 0
};

bool dBc_c::_checkFootAttr(u32 data) {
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

void dBc_c::_checkHeadAttr(u32 data) {
    u8 type = data >> 16;
    if (l_attrTable[mHeadUnitType] > l_attrTable[type]) {
        mHeadUnitType = type;
        mHeadAttr = data;
    }
}

void dBc_c::_checkWallAttr(u32 data, int dir) {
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

u32 dBc_c::getSakaUpDown(u8 dir, u32 subkind) {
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

bool dBc_c::checkBg(float x, float y, u8 layer, u8 p4, u32 flags) {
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
        if (((int) x) & 8) {
            f |= 1;
        }
        if (((int) -y) & 8) {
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

u32 dBc_c::checkRidePlayer(dActor_c *player, u32 flags) {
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
                mpCtrHead = nullptr;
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
    u32 sensorFlags = mpSensorWall->mFlags;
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
    mpSensorWall->mFlags &= ~BIT_FLAG(25);
    u32 flags = wall1 | checkWallCommon(dir ^ 1, sensorFlags & ~BIT_FLAG(25));
    mFlags |= flags;
    return flags;
}

u32 dBc_c::checkBgMameBlockPlr(u8 dir) {
    sBcMany *sensor = mpSensorWall->asMany();
    float infF;
    float supF;
    int sup;
    int inf;
    if (sensor->mInfMargin < sensor->mSupMargin) {
        sup = sensor->mSupMargin;
        inf = sensor->mInfMargin;
        infF = inf / 4096.0f;
        supF = sup / 4096.0f;
    } else {
        sup = sensor->mSupMargin;
        inf = sensor->mInfMargin;
        infF = sup / 4096.0f;
        supF = inf / 4096.0f;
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

bool dBc_c::checkRideAgain(dActor_c *player, u32 flags) {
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
    int sup = mpSensorFoot->asMany()->mSupMargin;
    int inf = mpSensorFoot->asMany()->mInfMargin;

    float infF;
    float supF;
    if (inf < sup) {
        infF = inf / 4096.0f;
        supF = sup / 4096.0f;
    } else {
        infF = sup / 4096.0f;
        supF = inf / 4096.0f;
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

    int tileX = (int) (mpOwnerPos->x + infF) & 0xfff0;
    int tileY = (int) (-mpOwnerPos->y);

    switch (kindSub) {
        case 0:
            tileX += 32;
            break;
        case 1:
            tileX += 16;
            break;
        case 16:
            tileX += 16;
            if (!(mPlayerFlags & BIT_FLAG(3))) {
                return false;
            }
            break;
        default:
            return false;
    }
    u16 a = mpOwnerPos->x + supF;
    u16 b = tileX;
    if (a < b) {
        if (kindSub == 16) {
            warpPos->x = b - 8;
        } else {
            warpPos->x = b - 16;
        }
        warpPos->y = -(tileY & 0xfff0);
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
    int sup = mpSensorHead->asMany()->mSupMargin;
    int inf = mpSensorHead->asMany()->mInfMargin;

    float infF;
    float supF;
    if (inf < sup) {
        infF = inf / 4096.0f;
        supF = sup / 4096.0f;
    } else {
        infF = sup / 4096.0f;
        supF = inf / 4096.0f;
    }

    if (std::fabs(supF - infF) > 31.0f) {
        return false;
    }

    u16 tileX = mpOwnerPos->x + infF;
    u16 tileY = -(mpOwnerPos->y + mpSensorHead->asMany()->mOffset / 4096.0f + 1.0f);

    u32 type = _getUnitType(tileX, tileY, mLayer);
    if (!(type & BIT_FLAG(16))) {
        return false;
    }

    u32 kind = _getUnitKind(tileX, tileY, mLayer);
    u32 kindSub = kind & 0xff;

    tileX &= 0xfff0;

    switch (kindSub) {
        case 2:
            tileX += 32;
            break;
        case 3:
            tileX += 16;
            break;
        case 18:
            tileX += 16;
            if (!(mPlayerFlags & BIT_FLAG(3))) {
                return false;
            }
            break;
        default:
            return false;
    }
    u16 a = mpOwnerPos->x + supF;
    if (a < tileX) {
        if (kindSub == 18) {
            warpPos->x = tileX - 8;
        } else {
            warpPos->x = tileX - 16;
        }
        warpPos->y = -(tileY & 0xfff0);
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

bool dBc_c::checkDokanLR(mVec3_c *, u8, int *, float, float) {
    // [TODO]
}

bool dBc_c::checkVine(sBcMany *bc) {
    // [TODO]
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

bool dBc_c::checkWallSegment(nw4r::math::SEGMENT3 *segment) {
    int res = FALSE;
    mVec3_c start = segment->mStart;
    u32 flags = mpSensorWall->mFlags;
    BOOL cond = FALSE;
    if (segment->mStart.x > segment->mEnd.x) {
        cond = TRUE;
    }
    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        bool cond2 = true;
        if (!cond) {
            mVec2_c unk(bg->m_a0.x, bg->m_a0.y);
            int tmp = unk.x < segment->mStart.x;
            if (tmp) {
                cond2 = false;
            }
        } else {
            mVec2_c unk(bg->m_a0.x, bg->m_a0.y);
            int tmp = unk.x > segment->mStart.x;
            if (tmp) {
                cond2 = false;
            }
        }
        if (
            cond2 &&
            bg->fn_80080e40(this, flags, false) &&
            bg->m_d4 == 0 &&
            (bg->mFlags2 < 5 || bg->mFlags2 > 9) &&
            bg->fn_80080900(segment, nullptr, true)
        ) {
            if (bg->fn_80080670(0.0f, &start)) {
                segment->mEnd = segment->mStart;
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
    bool isHit = checkWallSegment(&seg);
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

    float currX = start.x;
    float currY = start.y;
    float endX = end.x;
    float endY = end.y;

    float diffY = endY - currY;
    float diffX = endX - currX;
    float slope = std::fabs(diffY / diffX);

    float maxX = dBg_c::m_bg_p->getMaxLeftPos();
    s16 maxX1 = maxX;
    s16 maxX2 = maxX1;

    float maxY = dBg_c::m_bg_p->getD();
    s16 maxY1 = maxY;
    s16 maxY2 = maxY1;

    while (currX != endX) {
        sLib::chase(&currX, endX, 1.0f);
        if (maxX1 != ((s16) currX) >> 3 || maxY1 != ((s16) currY) >> 3) {
            maxX1 = ((s16) currX) >> 3;
            maxY1 = ((s16) currY) >> 3;
            switch (checkHitMameBlock(currX, currY, mLayer)) {
                case 0:
                    if (wallX != nullptr) {
                        *wallX = currX;
                    }
                    return true;
                case 2: {
                    if (maxX2 != ((s16) currX) >> 4 || maxY2 != ((s16) currY) >> 4) {
                        maxX2 = ((s16) currX) >> 4;
                        maxY2 = ((s16) currY) >> 4;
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

bool dBc_c::checkHeadSegment(nw4r::math::SEGMENT3 *segment) {
    int res = FALSE;
    mVec3_c start = segment->mStart;
    u32 flags = mpSensorHead->mFlags;

    for (dBg_ctr_c *bg = dBg_ctr_c::mEntryN; bg != nullptr; bg = bg->mpNext) {
        mVec2_c unk(bg->m_a0.x, bg->m_a0.y);
        int tmp = unk.y >= segment->mStart.y;
        if (
            tmp &&
            bg->fn_80080e40(this, flags, false) &&
            bg->m_d4 == 0 &&
            (bg->mFlags2 < 5 || bg->mFlags2 > 9) &&
            bg->fn_80080900(segment, nullptr, true)
        ) {
            if (bg->fn_80080670(0.0f, &start)) {
                segment->mEnd = segment->mStart;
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
    bool isHit = checkHeadSegment(&seg);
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
        u16 tileY = toTileU(-currY);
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
                    y = -(((u16) (-currY) & 0xFFF8) + 8);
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
        switch (mpSensorFoot->mFlags & SENSOR_TYPE_MASK) {
            case SENSOR_IS_ONE: {
                sBcOne *bc = mpSensorFoot->asOne();
                ofs->x = bc->mX / 4096.0f;
                ofs->y = bc->mX / 4096.0f;
                ofs->z = bc->mY / 4096.0f;
                break;
            }
            case SENSOR_IS_MANY: {
                sBcMany *bc = mpSensorFoot->asMany();
                if (bc->mInfMargin < bc->mSupMargin) {
                    ofs->x = bc->mInfMargin / 4096.0f;
                    ofs->y = bc->mSupMargin / 4096.0f;
                } else {
                    ofs->x = bc->mSupMargin / 4096.0f;
                    ofs->y = bc->mInfMargin / 4096.0f;
                }
                ofs->z = bc->mOffset / 4096.0f;
                break;
            }
        }
        return true;
    }

    return false;
}

bool dBc_c::getHeadOfs(mVec3_c *ofs) {
    if (mpSensorHead != nullptr) {
        switch (mpSensorHead->mFlags & SENSOR_TYPE_MASK) {
            case SENSOR_IS_ONE: {
                sBcOne *bc = mpSensorHead->asOne();
                ofs->x = bc->mX / 4096.0f;
                ofs->y = bc->mX / 4096.0f;
                ofs->z = bc->mY / 4096.0f;
                break;
            }
            case SENSOR_IS_MANY: {
                sBcMany *bc = mpSensorHead->asMany();
                if (bc->mInfMargin < bc->mSupMargin) {
                    ofs->x = bc->mInfMargin / 4096.0f;
                    ofs->y = bc->mSupMargin / 4096.0f;
                } else {
                    ofs->x = bc->mSupMargin / 4096.0f;
                    ofs->y = bc->mInfMargin / 4096.0f;
                }
                ofs->z = bc->mOffset / 4096.0f;
                break;
            }
        }
        return true;
    }

    return false;
}

bool dBc_c::getWallOfs(mVec3_c *ofs, int dir) {
    if (mpSensorWall != nullptr) {
        switch (mpSensorWall->mFlags & SENSOR_TYPE_MASK) {
            case SENSOR_IS_ONE: {
                sBcOne *bc = mpSensorWall->asOne();
                ofs->x = bc->mX / 4096.0f;
                ofs->y = bc->mY / 4096.0f;
                ofs->z = bc->mY / 4096.0f;
                break;
            }
            case SENSOR_IS_MANY: {
                sBcMany *bc = mpSensorWall->asMany();
                ofs->x = bc->mOffset / 4096.0f;
                if (bc->mInfMargin < bc->mSupMargin) {
                    ofs->y = bc->mInfMargin / 4096.0f;
                    ofs->z = bc->mSupMargin / 4096.0f;
                } else {
                    ofs->y = bc->mSupMargin / 4096.0f;
                    ofs->z = bc->mInfMargin / 4096.0f;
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
    mpCtrHead = ctr;
    m_34.x = pos.x - ctr->m_58.x;
    m_34.y = pos.y - ctr->m_58.y;
}

u32 dBc_c::_checkObjFootLoop(u32 flags, float x) {
    u32 res = _checkObjFoot(flags, 0.0f);
    if (res == 0) {
        res = _checkObjFoot(flags, dBg_c::m_bg_p->mLoopOffsetX);
    }
    if (res == 0) {
        res = _checkObjFoot(flags, -dBg_c::m_bg_p->mLoopOffsetX);
    }
    return res;
}
