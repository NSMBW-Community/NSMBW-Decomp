#include <game/common/d_bg.hpp>
#include <game/common/d_bg_global.hpp>
#include <game/common/d_bg_lib.hpp>
#include <game/common/d_bg_parameter.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/common/d_res_mng.hpp>
#include <game/common/d_actor/d_a_player_manager.hpp>
#include <game/common/d_actor/d_a_player_demo_manager.hpp>
#include <game/common/d_audio.hpp>
#include <game/common/d_info.hpp>
#include <game/common/d_rail.hpp>
#include <game/common/d_p_switch_manager.hpp>
#include <game/SMachine/m_heap.hpp>
#include <game/SMachine/m_video.hpp>
#include <game/SComponent/c_math.hpp>
#include <game/SStandard/core/s_lib.hpp>
#include <constants/sound_list.h>
#include <constants/game_constants.h>
#include <lib/MSL/math.h>
#include <lib/MSL/string.h>

dHeapSize_c dBg_c::m_HeapSize(0x10000);
EGG::FrmHeap *dBg_c::m_FrmHeap_p = nullptr;
dBg_c *dBg_c::m_bg_p = nullptr;

void dBg_c::bg_createHeap() {
    if (m_FrmHeap_p != nullptr) {
        return;
    }
    m_FrmHeap_p = mHeap::createFrmHeap(
        m_HeapSize.mSize, EGG::Heap::getCurrentHeap(),
        nullptr, 0x20, mHeap::OPT_NONE
    );
}

void dBg_c::bg_destroyHeap() {
    if (m_FrmHeap_p == nullptr) {
        return;
    }

    m_FrmHeap_p->destroy();
    m_FrmHeap_p = nullptr;
}

dBg_c::dBg_c() {
    m_bg_p = this;
    mBgCheckBuffer = nullptr;

    mLookatRelated1[0] = 0.0f;
    mLookatRelated1[1] = 0.0f;
    mLookatRelated1[2] = 0.0f;
    mLookatRelated1[3] = 0.0f;

    mLookatRelated2[0] = 0.0f;
    mLookatRelated2[1] = 0.0f;
    mLookatRelated2[2] = 0.0f;

    mSomeSize.set(0.0f, 0.0f);
    mPrevSomeSize.set(0.0f, 0.0f);
    mSomePos.set(0.0f, 0.0f);
    mPrevSomePos.set(0.0f, 0.0f);
    mMoreFloats6[0] = 0.0f;
    mMoreFloats6[1] = 0.0f;
    mLoopOffsetX = 0.0f;
    mLoopOffsetY = 0.0f;
    mSomeParameterPos.set(0.0f, 0.0f);
    mMoreFloats7[1] = 0.0f;
    mMoreFloats7[2] = 0.0f;
    m_8fe04 = 0.0f;
    mMoreFloats7[3] = 0.0f;
    mMoreFloats7[4] = 0.0f;
    mMoreFloats7[5] = 0.0f;
    mMoreFloats7[6] = 0.0f;

    for (int i = 0; i < (int) ARRAY_SIZE(mWaveRelated); i++) {
        mWaveRelated[i] = -999999.0f;
    }

    mDispScale = 1.0f;
    mSomeScale = 1.0f;
    mMoreFloats3[0] = 1.0f;
    mMoreFloats3[1] = 0.0f;
    mZoomDenom = 1.0f;
    mMoreFloats3[2] = -999999.0f;
    mU8s[0] = 0;
    mU8s[1] = 0;
    mU8s[2] = 0;
    m_8ffbc = 0;
    mLLimit = 0.0f;
    mRLimit = 0.0f;
    mULimit = 0.0f;
    mDLimit = 0.0f;
    mLLimitSingle = 0.0f;
    mRLimitSingle = 0.0f;
    mULimitSingle = 0.0f;
    mDLimitSingle = 0.0f;
    mLLimitMulti = 0.0f;
    mRLimitMulti = 0.0f;
    mULimitMulti = 0.0f;
    mDLimitMulti = 0.0f;
    m_90008 = 0;
    m_90009 = 0;
    m_9000a = 0;
    mMoreFloats7[0] = 0.0f;
    m_90018 = 1.0f;
    m_9001c = 0;
    m_90020 = 0.0f;
    m_90024 = 0;
    mMoreFloats5[0] = 1.0f;
    mMoreFloats5[3] = 0.0f;
    mMoreFloats5[4] = 0.0f;
    m_9007c = 0;
    m_90080 = 0;
    m_90084 = 0.0f;
    m_90088 = 0;
    m_9008a = 0;
    mZoomTargetType = 0;
    mZoomTargetSubtype = 0;
    m_90090 = 0;
    mScrollID = 0;
    m_90092 = 0;
    m_90093 = 0;
    mZoomCounter = 0;
    m_900b4 = 0;

    mCallbackFunc = &dBg_c::fn_8007ac40;
    mTex[0] = nullptr;
    mTex[1] = nullptr;
    mTex[2] = nullptr;
    mTexProc = nullptr;
    initAutoScroll();
    m_9095c = 0;
    InitWmSwitchPushed();
}

dBg_c::~dBg_c() {
    m_bg_p = nullptr;
}

u64 dBg_c::getBgCheckBuff(u16 idx) {
    return mBgCheckBuffer[idx];
}

u64 *dBg_c::getpBgCheckBuff(u16 idx) {
    return &mBgCheckBuffer[idx];
}

u64 dBg_c::CvtBgCheckFromUnitNo(u16 unitNo) {
    int tileset = unitNo >> 10;

    u16 fullUnitNo = unitNo;
    unitNo &= 0x3FF;

    u64 bgCheckVal = getBgCheckBuff(unitNo);
    u64 bgCheck = dBgLib::ChangeCheckNo(bgCheckVal, fullUnitNo);

    if (unitNo > 256) {
        u32 typeInfo = bgCheck >> 32;
        u32 kindInfo = bgCheck & 0xFFFFFFFF;
        if ((typeInfo & 0x400) && tileset != 0) {
            typeInfo &= ~0x400;
            bgCheck = ((u64) typeInfo << 32) | kindInfo;
        }
    }
    return bgCheck;
}

dBgUnit_c *dBg_c::__GetUnitPointer(u16 x, u16 y, u8 layer, int *param_5, bool b) {
    int file = dScStage_c::getInstance()->mCurrFile;
    dBgUnit_c *bgUnit = dBgGlobal_c::ms_pInstance->GetBgUnitP(file, layer);
    return bgUnit->GetBuffPos(x, y, param_5, b);
}

u16 dBg_c::GetUnitNumber(u16 x, u16 y, u8 layer, bool change) {
    dBgUnit_c *unit = __GetUnitPointer(x, y, layer, nullptr, false);

    u16 unitNumber = -1;
    if (unit != nullptr) {
        if (change) {
            unitNumber = dBgLib::ChangeUnitNo(unit->mUnitNumber);
        } else {
            unitNumber = unit->mUnitNumber;
        }
    }
    return unitNumber;
}

u16 dBg_c::GetMaskedUnitNumber(u16 x, u16 y, u8 layer) {
    u16 data = GetUnitNumber(x, y, layer, true);
    if (data != 0xffff) {
        data &= 0x3ff;
    }
    return data;
}

u64 dBg_c::GetBgCheckData(u16 x, u16 y, u8 layer) {
    dBgUnit_c *data = __GetUnitPointer(dScStage_c::getLoopPosX(x), y, layer, nullptr, false);
    return CvtBgCheckFromUnitNo(data->mUnitNumber);
}

u32 dBg_c::GetUnitTypeInfo(u16 x, u16 y, u8 layer) {
    return GetBgCheckData(x, y, layer) >> 32;
}

u32 dBg_c::GetUnitKindInfo(u16 x, u16 y, u8 layer) {
    return GetBgCheckData(x, y, layer) & 0xFFFFFFFF;
}

void dBg_c::CoinGetCommon(u16 x, u16 y, int layer, u16 *flags, u16 *mask, u16 *index) {
    int file = dScStage_c::getInstance()->mCurrFile;

    int idx = ((y / 256) & 0x0F) << 10;
    idx += ((y / 16) & 0x0F) << 0;
    idx += ((x / 256) & 0x1F) << 4;

    *flags = dBgParameter_c::ms_Instance_p->getOneGetBuff(file, idx, layer);
    *mask = dBgUnit_c::getBitCheckDataTBL((x / 16) & 0xF);
    *index = idx;
}

void dBg_c::CoinGetBitSet(u16 x, u16 y, int layer) {
    u16 index;
    u16 flags;
    u16 mask;
    CoinGetCommon(x, y, layer, &flags, &mask, &index);
    flags |= mask;
    dBgParameter_c::ms_Instance_p->setOneGetBuff(dScStage_c::getInstance()->mCurrFile, index, layer, flags);
}

bool dBg_c::CoinGetBitCheck(u16 x, u16 y, int layer) {
    u16 index;
    u16 flags;
    u16 mask;
    CoinGetCommon(x, y, layer, &flags, &mask, &index);
    return (flags & mask) != 0;
}

void dBg_c::BgUnitChange(u16 x, u16 y, int layer, u16 unitNo) {
    if (unitNo == 2 && dPSwManager_c::ms_instance->checkSwitch(dPSwManager_c::SW_TYPE_0)) {
        unitNo = 4;
    }
    int idk;
    dBgUnit_c *unit = __GetUnitPointer(x, y, layer, &idk, true);
    if (idk != 0) {
        u16 unused = 0;
        if (dBgLib::OnlyGetUnitCheck(unit->mUnitNumber, &unused)) {
            CoinGetBitSet(x, y, layer);
        }

        u16 unitNoChanged = dBgUnit_c::getChangeUnitNumberTBL(unitNo);
        if (unitNoChanged == 0xffff) {
            if (unitNo == 138) {
                unit->mUnitNumber &= 0x3ff;
            } else if (unitNo == 139) {
                unit->mUnitNumber |= 0x400;
            }
        } else {
            unit->mUnitNumber = unitNoChanged;
            mTex[layer]->setUnitChange(x / 16, y / 16, unitNoChanged);
        }
    }
}

bool dBg_c::CheckExistLayer(u8 layer) {
    dScStage_c *stage = dScStage_c::getInstance();
    dBgGlobal_c *g = dBgGlobal_c::ms_pInstance;
    switch (layer) {
        case 0:
            return true;
        case 1:
            if (g->mData[stage->mCurrFile].mLayer1 != 0) {
                return true;
            }
            break;
        case 2:
            if (g->mData[stage->mCurrFile].mLayer2 != 0) {
                return true;
            }
            break;
    }
    return false;
}

void dBg_c::CreateBgCheckBuffer() {
    mBgCheckBuffer = new(m_FrmHeap_p, 4) u64[0x400];

    int file = dScStage_c::getInstance()->mCurrFile;

    char path[64];
    char arcName[64];

    for (int i = 0; i < 4; i++) {
        char *env = dBgGlobal_c::ms_pInstance->getEnvironment(file, i);

        if (env[0] != '\0') {
            sprintf(path, "BG_chk/d_bgchk_%s.bin", env);
            sprintf(arcName, "%s", env);

            nw4r::g3d::ResFile data = dResMng_c::m_instance->getRes(arcName, path);
            for (int j = 0; j < 0x100; j++) {
                u64 *buff = getpBgCheckBuff(i * 0x100 + j);
                *buff = data.ofs_to_ptr_raw<u64>(0)[j];
            }
        }
    }
}

void dBg_c::DispScaleCalc() {
    float scale = mDispScale;
    if (scale == 0.0f) {
        scale = 1.0f;
    }
    dBgParameter_c::ms_Instance_p->mSize.x = mVideo::l_rayoutWidthF / scale;
    dBgParameter_c::ms_Instance_p->mSize.y = mVideo::l_rayoutHeightF / scale;
}

void dBg_c::CreateBgTex() {
    mTexMng.create(mHeap::g_gameHeaps[mHeap::GAME_HEAP_MEM2]);

    u16 texL = getL() / 16.0f;
    u16 texU = -getU() / 16.0f;

    u16 iMu = getU();
    u16 iMd = getD();
    u16 iw = getR() - getL();
    u16 ih = getU() - getD();

    if ((iw & 0xF) != 0) {
        iw >>= 4;
        iw++;
    } else {
        iw >>= 4;
    }

    if ((ih & 0xF) != 0) {
        ih >>= 4;
        ih++;
    } else {
        ih >>= 4;
        if ((iMu & 0xF) != 0) {
            ih++;
        }
        if ((iMd & 0xF) != 0) {
            ih++;
        }
    }

    if (dScStage_c::m_loopType == 0) {
        iw += 2;
        texL--;
    }
    ih += 2;
    texU--;

    mTex[0] = __createBgTex(0, texL, texU, iw, ih, 0, 4);
    if (CheckExistLayer(1)) {
        mTex[1] = __createBgTex(1, texL, texU, iw, ih, 127, 3);
    }
    if (CheckExistLayer(2)) {
        mTex[2] = __createBgTex(2, texL, texU, iw, ih, 3, -1);
        mTexProc = new(m_FrmHeap_p, 4) dShareBgTexProc_c();
        mTexProc->create(mTex[2], m_FrmHeap_p);
    }
}

void dBg_c::RemoveBgTex() {
    delete mTexProc;
    mTexProc = nullptr;
    for (int i = 0; i < 3; i++) {
        delete mTex[i];
        mTex[i] = nullptr;
    }
}

bgTex_c *dBg_c::__createBgTex(int layer, u16 tw, u16 th, u16 w, u16 h, int i1, int i2) {
    bgTex_c *tex = nullptr;
    dScStage_c *stage = dScStage_c::getInstance();
    dBgGlobal_c *bgGlobal = dBgGlobal_c::ms_pInstance;

    dBgUnit_c *bgUnit = bgGlobal->GetBgUnitP(stage->mCurrFile, layer);
    if (bgUnit != nullptr) {
        tex = new(m_FrmHeap_p, 4) bgTex_c();
        tex->create(tw, th, w, h, i1, i2, mHeap::g_gameHeaps[0], layer);
        bool check = false;

        char *env = bgGlobal->getEnvironment(stage->mCurrFile, 1);
        if (env[0] != '\0' &&
            (strcmp(env, "Pa1_nohara") == 0 || strcmp(env, "Pa1_nohara2") == 0 || strcmp(env, "Pa1_daishizen") == 0)) {
            check = true;
        }

        for (u16 y = 0; y < tex->mYCount; y++) {
            u16 x = 0;
            if (tex->mXCount == 0) {
                continue;
            }
            unsigned int unitX, unitY;
            unitY = (y + th) * 16;
            while (x < tex->mXCount) {
                unitX = (x + tw) * 16;
                u16 unitNo = GetUnitNumber(unitX, unitY, layer, false);
                if (unitNo == 0xffff) {
                    unitNo = UNIT_0;
                }
                if (
                    check &&
                    (unitNo >= UNIT_GRASS_L && unitNo <= UNIT_GRASS_R ||
                        unitNo >= UNIT_FLOWER_1 && unitNo <= UNIT_FLOWER_3 ||
                        unitNo >= UNIT_GRASS_FLOWER_1 && unitNo <= UNIT_GRASS_FLOWER_3)
                ) {
                    int grassIdx = mGrassCount;
                    int flowerIdx = mFlowerCount;
                    dBgAnimObj_c animObj;
                    animObj.mX = unitX + 8;
                    animObj.mY = -(float) (unitY + 16);
                    if (
                        unitNo >= UNIT_GRASS_L && unitNo <= UNIT_GRASS_R ||
                        unitNo >= UNIT_GRASS_FLOWER_1 && unitNo <= UNIT_GRASS_FLOWER_3
                    ) {
                        if (unitNo >= UNIT_GRASS_L && unitNo <= UNIT_GRASS_R) {
                            animObj.mType = unitNo - UNIT_GRASS_L;
                        } else {
                            animObj.mType = unitNo - UNIT_GRASS_FLOWER_1 + 1; // use center grass style
                        }
                        dBgAnimObj_c animObjGrass = animObj;
                        mGrass[grassIdx] = animObjGrass;
                        if (grassIdx < 100) {
                            grassIdx++;
                        }
                        mGrassCount = grassIdx;
                    }
                    if (
                        unitNo >= UNIT_FLOWER_1 && unitNo <= UNIT_FLOWER_3 ||
                        unitNo >= UNIT_GRASS_FLOWER_1 && unitNo <= UNIT_GRASS_FLOWER_3
                    ) {
                        if (unitNo >= UNIT_FLOWER_1 && unitNo <= UNIT_FLOWER_3) {
                            animObj.mType = unitNo - UNIT_FLOWER_1;
                        } else {
                            animObj.mType = unitNo - UNIT_GRASS_FLOWER_1;
                        }
                        dBgAnimObj_c animObjFlower = animObj;
                        mFlowers[flowerIdx] = animObjFlower;
                        // [BUG: should use flowerIdx here]
                        if (grassIdx < 100) {
                            flowerIdx++;
                        }
                        mFlowerCount = flowerIdx;
                    }
                    unitNo = UNIT_0;
                }
                tex->setOpaBuffer(x, y, unitNo);
                x++;
            }
        }
    }
    return tex;
}

void dBg_c::EntryWakuCoin(u32 p1, u16 x, u16 y, int layer) {
    if (mBgThingsRelated > 255) {
        return;
    }
    sBgThing *thing = nullptr;
    for (int i = 0; i < 256; i++) {
        if (mBgThings[i].mSomeCounter == 0) {
            thing = &mBgThings[i];
            break;
        }
    }
    thing->mX = x;
    thing->mY = y;
    thing->mLayer = layer;
    if (p1 == 42) {
        thing->mSomeCounter = 28;
        thing->mUnitNo = 4;
    } else {
        thing->mUnitNo = 4;
        if (p1 == 40) {
            thing->mSomeCounter = 32;
        } else {
            thing->mSomeCounter = 56;
        }
    }
    BgUnitChange(x, y, layer, 0);
}

void dBg_c::SetWakuCoin() {
    for (int i = 0; i < 256; i++) {
        sBgThing *thing = &mBgThings[i];
        if (thing->mSomeCounter == 0) {
            continue;
        }
        thing->mSomeCounter--;
        if (thing->mSomeCounter != 0) {
            continue;
        }
        BgUnitChange(thing->mX, thing->mY, thing->mLayer, thing->mUnitNo);
        mBgThingsRelated--;

        mVec2_c pos;
        pos.x = thing->mX;
        pos.y = -thing->mY;
        dAudio::SoundEffectID_t(SE_OBJ_COIN_APP).playMapSound(pos, 0);
    }
}

void dBg_c::setWaterInWave(float x, float y, u8 type) {
    for (int i = 0; i < 20; i++) {
        if (!mWaveActive[i]) {
            mWaveActive[i] = true;
            mWaveX[i] = x;
            mWaveY[i] = y;
            mWaveType[i] = type;
            return;
        }
    }
}

void dBg_c::setBubble(float x, float y, u8 type, u8 type2) {
    for (int i = 0; i < 200; i++) {
        if (mBubbleType[i] == 0) {
            mBubbleType[i] = type;
            mBubbleX[i] = x;
            mBubbleY[i] = y;
            mBubbleType2[i] = type2;
            return;
        }
    }
}

void dBg_c::InitWmSwitchPushed() {
    dInfo_c *info = dInfo_c::m_instance;
    mTexMng.mIsWmSwitchPushed = false;
    if (info->mIsWmSwitchHit) {
        mTexMng.mIsWmSwitchPushed = true;
    }
    if (dInfo_c::mGameFlag & dInfo_c::GAME_FLAG_MULTIPLAYER_MODE) {
        mTexMng.mIsWmSwitchPushed = true;
    }
}

bool dBg_c::IsWmSwitchPushed() {
    return mTexMng.mIsWmSwitchPushed;
}

dPanelObjMgr_c *dBg_c::getPanelObjMgr(int idx) {
    return &mTex[idx]->mPanelObjMgr;
}

bool dBg_c::dBg_isFlyPlayer() {
    bool res = false;
    u8 scrInfo = daPyMng_c::getActScrollInfo();
    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *pl = daPyMng_c::getPlayer(i);
        if (pl != nullptr && (scrInfo & (1 << i))) {
            if (pl->mScrollMode == dAcPy_c::SCROLL_MODE_VERTICAL || pl->mScrollMode == dAcPy_c::SCROLL_MODE_CLOUD) {
                res = true;
            }
        }
    }
    return res;
}

int dBg_c::dBg_isCloudFlyPlayer() {
    int res = false;
    u8 scrInfo = daPyMng_c::getActScrollInfo();
    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *pl = daPyMng_c::getPlayer(i);
        if (pl != nullptr && ((scrInfo & (1 << i)) != 0)) {
            if (pl->mScrollMode == dAcPy_c::SCROLL_MODE_CLOUD) {
                res = true;
            }
        }
    }
    return res;
}

int dBg_c::dBg_isCloudFlyPlayerMulti() {
    bool res = false;
    u8 scrInfo = daPyMng_c::getActScrollInfo();
    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *pl = daPyMng_c::getPlayer(i);
        if (pl != nullptr && (scrInfo & (1 << i))) {
            if (pl->mScrollMode == dAcPy_c::SCROLL_MODE_CLOUD) {
                dBgParameter_c *param = dBgParameter_c::ms_Instance_p;
                if (pl->mPc.m_30.y > param->mPos.y - 160.0f && mDispScale < 0.7f || mDispScale >= 0.7f && pl->mPc.m_30.y > param->mPos.y - 48.0f) {
                    res = true;
                }
            }
        }
    }
    return res;
}

u16 dBg_c::dBg_getUpLimitScroll(u8 layer) {
    dCdFile_c *file = dCd_c::getFileP(dScStage_c::getInstance()->mCurrFile);
    int scrollID = file->getAreaScroll(file->getAreaID(layer));
    return file->getScrollDataP(scrollID)->mUpLimit;
}

int dBg_c::dBg_getScrlAreaDataSize(u8 layer) {
    dCdFile_c *file = dCd_c::getFileP(dScStage_c::getInstance()->mCurrFile);
    return file->mScrlAreaCount;
}

sScrollAreaData *dBg_c::dBg_getScrlAreaDataP(u8 layer, u8 idx) {
    dCdFile_c *file = dCd_c::getFileP(dScStage_c::getInstance()->mCurrFile);
    return file->getScrlAreaDataP(idx);
}

float dBg_c::fn_80078860(float f) {
    float tmp = f;
    switch (mZoomRelated) {
        case 1: tmp = 19.0f / 14.0f; break;
        case 16: tmp = 10.0f / 7.0f; break;
        case 2: tmp = 12.0f / 7.0f; break;
        case 3: tmp = 2.0f; break;

        case 4:
            tmp = mZoomDenom;
            tmp = 1.0f / tmp;
            break;
        case 5:
            f = 1.0f;
            tmp = 0.7f;
            break;
        case 6: tmp = 1.0f; break;
        case 7:
            f = 0.7f;
            tmp = 1.0f;
            break;
        case 8: tmp = 1.0f; break;
        case 9: tmp = 17.0f / 14.0f; break;

        case 10:
            f = 1.0f;
            tmp = 1.0f;
            break;
        case 11:
            f = 1.0f;
            tmp = 17.0f / 14.0f;
            break;
        case 12:
            f = 1.0f;
            tmp = 19.0f / 14.0f;
            break;
        case 13:
            f = 1.0f;
            tmp = 10.0f / 7.0f;
            break;
        case 14:
            f = 1.0f;
            tmp = 12.0f / 7.0f;
            break;
        case 15:
            f = 1.0f;
            tmp = 2.0f;
            break;

        case 17:
            f = 3.0f / 4.0f;
            tmp = 3.0f / 4.0f;
            break;
        case 18:
            f = 3.0f / 4.0f;
            tmp = 1.0f;
            break;
        case 19:
            f = 3.0f / 4.0f;
            tmp = 17.0f / 14.0f;
            break;
        case 20:
            f = 3.0f / 4.0f;
            tmp = 19.0f / 14.0f;
            break;
        case 21:
            f = 3.0f / 4.0f;
            tmp = 10.0f / 7.0f;
            break;
        case 22:
            f = 3.0f / 4.0f;
            tmp = 12.0f / 7.0f;
            break;
        case 23:
            f = 3.0f / 4.0f;
            tmp = 2.0f;
            break;
    }
    return f + mZoomWeight * (tmp - f);
}

float dBg_c::getMaxLeftPos() {
    float maxLeft = mL;
    if (mZoomTargetType != 1 && mZoomTargetType != 4 && 1.0f / getDispScale() < getZoomTargetMax_Common()) {
        maxLeft +=
            getZoomTargetMax_Common() * mVideo::getLayoutWidth() * 0.5f -
            1.0f / getDispScale() * mVideo::getLayoutWidth() * 0.5f;
    }
    return maxLeft;
}

float dBg_c::getLeftLimit() {
    float maxLeft = mLLimit;
    if (mZoomTargetType != 1 && mZoomTargetType != 4 && 1.0f / getDispScale() < getZoomTargetMax_Common()) {
        maxLeft +=
            getZoomTargetMax_Common() * mVideo::getLayoutWidth() * 0.5f -
            1.0f / getDispScale() * mVideo::getLayoutWidth() * 0.5f;
    }
    return maxLeft;
}

float dBg_c::getMaxRightPos() {
    float maxRight = mR;
    if (mZoomTargetType != 1 && mZoomTargetType != 4 && 1.0f / getDispScale() < getZoomTargetMax_Common()) {
        maxRight -=
            getZoomTargetMax_Common() * mVideo::getLayoutWidth() * 0.5f -
            1.0f / getDispScale() * mVideo::getLayoutWidth() * 0.5f;
    }
    return maxRight;
}

float dBg_c::getRightLimit() {
    float maxRight = mRLimit;
    if (mZoomTargetType != 1 && mZoomTargetType != 4 && 1.0f / getDispScale() < getZoomTargetMax_Common()) {
        maxRight -=
            getZoomTargetMax_Common() * mVideo::getLayoutWidth() * 0.5f -
            1.0f / getDispScale() * mVideo::getLayoutWidth() * 0.5f;
    }
    return maxRight;
}

float dBg_c::getLeftLimitSingle() {
    return mLLimitSingle;
}

float dBg_c::getLeftLimitMulti() {
    return mLLimitMulti;
}

float dBg_c::getZoomTargetMin_Common() {
    float zoomTargetMode1[] = {
        1.0f, 1.0f, 1.0f, 1.4285715f,
        1.3571428f, 1.2142857f, 1.2142857f, 1.2142857f,
        0.5f, 1.2142857f, 1.2142857f
    };
    float zoomTargetMode3[] = {
        1.0f, 1.3571428f, 1.7142857f, 2.0f,
        1.2142857f, 1.4285715f, 1.1428572f, 2.0f,
        0.5f, 0.75f
    };
    float zoomTargetMode2[] = {
        1.0f, 1.0f, 1.0f, 1.3571428f, 1.3571428f,
        1.3571428f, 1.2142857f, 1.2142857f
    };
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        return zoomTargetMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        return zoomTargetMode2[mZoomTargetSubtype];
    } else {
        return zoomTargetMode3[mZoomTargetSubtype];
    }
}

float dBg_c::getZoomTargetMin() {
    return fn_80078860(getZoomTargetMin_Common());
}

float dBg_c::getZoomTargetMid_Common() {
    float zoomTargetMode1[] = {
        1.4285715f, 1.3571428f, 1.3571428f, 1.7142857f,
        1.7142857f, 1.7142857f, 1.7142857f, 1.4285715f,
        0.78571427f, 1.4642857f, 1.4285715f
    };
    float zoomTargetMode2[] = {
        1.3571428f, 1.3571428f, 1.3571428f, 1.3571428f,
        1.7142857f, 1.7142857f, 1.7142857f, 1.4642857f
    };
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        return zoomTargetMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        return zoomTargetMode2[mZoomTargetSubtype];
    } else {
        return getZoomTargetMin_Common();
    }
}

float dBg_c::getZoomTargetMid() {
    return fn_80078860(getZoomTargetMid_Common());
}

float dBg_c::getZoomTargetMax_Common() {
    float zoomTargetMode1[] = {
        1.3571428f, 1.7142857f, 2.0f, 1.7142857f,
        2.0f, 1.7142857f, 2.0f, 1.4285715f,
        1.0f, 1.7142857f, 2.0f
    };
    float zoomTargetMode2[] = {
        1.3571428f, 1.7142857f, 2.0f, 1.7142857f,
        2.0f, 2.0f, 2.0f, 1.7142857f
    };
    float res;
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        res = zoomTargetMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        res = zoomTargetMode2[mZoomTargetSubtype];
    } else {
        res = getZoomTargetMin_Common();
    }
    float lWidth = mVideo::l_rayoutWidthF;
    float ofsX = mLoopOffsetX;
    if (res * lWidth > ofsX) {
        res = mLoopOffsetX / mVideo::l_rayoutWidthF;
    }
    float lHeight = mVideo::l_rayoutHeightF;
    float ofsY = mLoopOffsetY;
    if (res * lHeight > ofsY) {
        res = mLoopOffsetY / mVideo::l_rayoutHeightF;
    }
    return res;
}

float dBg_c::getZoomTargetMax() {
    float res = fn_80078860(getZoomTargetMax_Common());
    float lWidth = mVideo::l_rayoutWidthF;
    float ofsX = mLoopOffsetX;
    if (res * lWidth > ofsX) {
        res = mLoopOffsetX / mVideo::l_rayoutWidthF;
    }
    float lHeight = mVideo::l_rayoutHeightF;
    float ofsY = mLoopOffsetY;
    if (res * lHeight > ofsY) {
        res = mLoopOffsetY / mVideo::l_rayoutHeightF;
    }
    mZoomDenom = 1.0 / res; // [1.0f was not used]
    return res;
}

float dBg_c::getZoomSpreadLine() {
    float zoomSpreadMode1[] = {
        0.55, 0.54, 0.54, 0.75, 0.72, 0.63, 0.63, 0.62, 0.26, 0.62, 0.62
    };
    float zoomSpreadMode2[] = {
        0.54, 0.54, 0.54, 0.72, 0.72, 0.72, 0.63, 0.62
    };
    float res = 0.0f;
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        res = zoomSpreadMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        res = zoomSpreadMode2[mZoomTargetSubtype];
    }
    return res;
}

float dBg_c::getZoomSpreadLine2() {
    float zoomSpreadMode1[] = {
        0.55, 0.72, 0.73, 0.75, 0.98, 0.63, 0.98, 0.62, 0.34, 0.78, 0.77
    };
    float zoomSpreadMode2[] = {
        0.54, 0.72, 0.73, 0.72, 0.98, 0.98, 0.98, 0.78
    };
    float res = 0.0f;
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        res = zoomSpreadMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        res = zoomSpreadMode2[mZoomTargetSubtype];
    }
    return res;
}

float dBg_c::getZoomShrinkLine() {
    float zoomSpreadMode1[] = {
        0.45, 0.39, 0.39, 0.6, 0.58, 0.49, 0.49, 0.48, 0.19, 0.48, 0.48
    };
    float zoomSpreadMode2[] = {
        0.39, 0.39, 0.39, 0.58, 0.58, 0.58, 0.49, 0.48
    };
    float res = 0.0f;
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        res = zoomSpreadMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        res = zoomSpreadMode2[mZoomTargetSubtype];
    }
    return res;
}

float dBg_c::getZoomShrinkLine2() {
    float zoomSpreadMode1[] = {
        0.45, 0.58, 0.59, 0.6, 0.83, 0.49, 0.83, 0.48, 0.26, 0.62, 0.64
    };
    float zoomSpreadMode2[] = {
        0.39, 0.58, 0.59, 0.58, 0.83, 0.83, 0.83, 0.62
    };
    float res = 0.0f;
    if (mZoomTargetType == 0 || mZoomTargetType == 1 || mZoomTargetType == 6 || mZoomTargetType == 7) {
        res = zoomSpreadMode1[mZoomTargetSubtype];
    } else if (mZoomTargetType == 2) {
        res = zoomSpreadMode2[mZoomTargetSubtype];
    }
    return res;
}

void dBg_c::calcLookatOffs() {
    dAcPy_c *player = daPyMng_c::getPlayer(daPyMng_c::getCtrlPlrNo());
    if (player != nullptr) {
        DispScaleCalc();
        calcLookatOffsLimit();
        calcLookatOffsX(player);
        calcLookatOffsY(player);
    }
}

void dBg_c::calcLookatOffsLimit() {
    dCdFile_c *file = dCd_c::getFileP(dScStage_c::getInstance()->mCurrFile);

    float scale = mDispScale;
    if (scale == 0.0f) {
        scale = 1.0f;
    }

    mLookatRelated1[2] = 32.0f / scale;
    mLookatRelated1[3] = 32.0f / scale;
    float smth1 = 80.0f;
    float smth2 = 72.0f;
    if (dBg_isCloudFlyPlayer() == 1 && (!mU8s[4] || mAutoscrolls[0].mActive)) {
        smth1 = 88.0f;
        smth2 = 88.0f;
        smth1 += file->getScrollDataP(mScrollID)->mXCloud;
        smth2 -= file->getScrollDataP(mScrollID)->mYCloud;
    } else {
        smth1 += file->getScrollDataP(mScrollID)->mX;
        smth2 -= file->getScrollDataP(mScrollID)->mY;
    }
    if (mU8s[4] && !mAutoscrolls[0].mActive) {
        smth1 += (int) file->getScrollDataP(mScrollID)->m_16;
        smth2 -= (int) file->getScrollDataP(mScrollID)->m_18;
    }
    smth1 += mLookatRelated2[3];
    smth2 -= mLookatRelated2[3];
    sLib::addCalc(&mLookatRelated2[0], smth1, 0.1f, 10.0f, 0.001f);
    sLib::addCalc(&mLookatRelated2[1], smth2, 0.1f, 10.0f, 0.001f);
}

void dBg_c::calcLookatOffsX(dActor_c *actor) {
    float deltaX = actor->mPosDelta.x;
    deltaX = deltaX * 0.333f;

    float tmp = m_8fda8;

    if (deltaX == 0.0f) {
        return;
    }

    float diff = deltaX - tmp;
    if (diff > 0.04f) {
        deltaX = m_8fda8 + 0.04f;
    } else if (diff < -0.04f) {
        deltaX = m_8fda8 - 0.04f;
    }

    if (deltaX > 1.6f) {
        deltaX = 1.6f;
    } else if (deltaX < -1.6f) {
        deltaX = -1.6f;
    }

    float b40 = mLookatRelated1[0];
    float b42 = mLookatRelated1[2];
    mLookatRelated1[0] = b40 + deltaX;
    if (b40 + deltaX > b42) {
        deltaX = b42 - b40;
        mLookatRelated1[0] = b42;
    } else if (b40 + deltaX < -mLookatRelated1[3]) {
        mLookatRelated1[0] = -mLookatRelated1[3];
        deltaX = mLookatRelated1[0] - b40;
    }

    m_8fda8 = deltaX;
}

void dBg_c::calcLookatOffsY(dActor_c *actor) {
    dAcPy_c *pl = (dAcPy_c *) actor;

    float h = mSomeSize.y;

    float tmp2 = mPlayerPosY;
    float tmp1 = pl->mPc.m_30.y;
    float deltaY = tmp1 - tmp2;

    float halfHeight2 = h * 0.5f - mLookatRelated2[0];
    float halfHeight = h * 0.5f - mLookatRelated2[1];

    if (deltaY > 0.0f) {
        mLookatRelated1[1] += deltaY;
        if (mLookatRelated1[1] >= halfHeight2) {
            mLookatRelated1[1] = halfHeight2;
        }
    } else if (deltaY < 0.0f) {
        mLookatRelated1[1] += deltaY;
        if (mLookatRelated1[1] <= -halfHeight) {
            mLookatRelated1[1] = -halfHeight;
        }
    } else {
        if (mLookatRelated1[1] >= halfHeight2) {
            mLookatRelated1[1] = halfHeight2;
        }
        if (mLookatRelated1[1] <= -halfHeight) {
            mLookatRelated1[1] = -halfHeight;
        }
    }
}

void dBg_c::initAutoScroll() {
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();
    dScStage_c *stage = dScStage_c::m_instance;

    mAutoscrolls[0].mActive = false;
    mAutoscrolls[0].mPos.x = bgParam->mPos.x;
    mAutoscrolls[0].mPos.y = bgParam->mPos.y;
    mAutoscrolls[0].m_0c = 0.0f;
    mAutoscrolls[0].m_10 = 0.0f;
    mAutoscrolls[0].m_14 = 0;
    mAutoscrolls[0].m_15 = 0;
    mAutoscrolls[0].m_16 = 0;
    mAutoscrolls[0].m_17 = 0;
    mAutoscrolls[0].m_18 = false;
    mAutoscrolls[0].m_19 = 0;
    m_9007c = 0;
    m_90080 = 0;
    m_90084 = 0.0f;
    m_9008c = 0;
    m_9008d = 1;
    if (stage->mCurrWorld != WORLD_2) {
        return;
    }
    if (stage->mCurrCourse != STAGE_CASTLE) {
        return;
    }
    if (stage->mCurrFile != 0) {
        return;
    }
    mAutoscrolls[0].m_0c = 0.6f;
}

void dBg_c::calcLoopAutoScroll() {
    dBgParameter_c *bgParam = dBgParameter_c::ms_Instance_p;
    float maxX = 6000.0f;

    mVec3_c unitVec;
    unitVec.x = 1.0f;
    unitVec.y = 0.0f;

    float actualY = bgParam->ySize() + getDownLimit();

    mVec3_c pos;
    pos.x = mAutoscrolls[0].mPos.x;
    pos.y = mAutoscrolls[0].mPos.y;
    pos.z = mAutoscrolls[0].mPos.z;
    mSomeParameterPos.x = bgParam->xStart();
    mSomeParameterPos.y = bgParam->yStart();


    if (m_90958 == 1) {
        if (bgParam->mPos.x > 2290.0f) {
            pos.x -= mLoopOffsetX;
        }
    } else if (m_90958 == 2) {
        if (bgParam->mPos.x > 3790.0f) {
            pos.x -= mLoopOffsetX;
        }
    } else if (m_90958 == 3) {
        if (bgParam->mPos.x > 5420.0f) {
            pos.x -= mLoopOffsetX;
        }
    }

    pos.y = actualY;

    float f2 = 0.6f;
    if (
        (bgParam->mPos.x > 675.0 && bgParam->mPos.x < 1100.0) ||
        (bgParam->mPos.x > 2280.0 && bgParam->mPos.x < 2700.0) ||
        (bgParam->mPos.x > 3820.0 && bgParam->mPos.x < 4300.0) ||
        (bgParam->mPos.x > 5420.0 && bgParam->mPos.x < 5900.0)
    ) {
        f2 = 4.8f;
    }
    if ((dActor_c::mExecStop & 8) == 0) {
        if (f2 <= 0.6f) {
            sLib::addCalc(&mAutoscrolls[0].m_0c, f2, 0.02f, 0.03f, 0.001f);
        } else {
            sLib::addCalc(&mAutoscrolls[0].m_0c, f2, 0.01f, 0.01f, 0.0001f);
        }
        pos.x += unitVec.x * mAutoscrolls[0].m_0c;
        pos.y += unitVec.y * mAutoscrolls[0].m_0c;
        pos.z = 0.0f;
    }
    if (pos.x > maxX) {
        pos.x = maxX;
    }
    mAutoscrolls[0].mPos = pos;
    float posX = pos.x;
    float posY = pos.y;
    mSomePos.set(posX, posY);

    float lWidth = mVideo::l_rayoutWidthF;
    float lHeight = mVideo::l_rayoutHeightF;
    float target = m_bg_p->getZoomTargetMin();

    mDispScale = 1.0f / target;
    mSomeSize.x = lWidth * (1.0f / mDispScale);
    mSomeSize.y = lHeight * (1.0f / mDispScale);
}

void dBg_c::calcAutoScroll() {
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();
    float bgW = bgParam->xSize();
    float bgH = bgParam->ySize();

    sRailInfoData *ri = dRail_c::getRailInfoP(mAutoscrolls[0].m_14);
    dScStage_c *stage = dScStage_c::m_instance;
    dCdFile_c *file = dCd_c::m_instance->getFileP(stage->mCurrFile);

    float calcArg, calcArg2;
    float leftLim = getLeftLimit();
    float rightLim = getRightLimit() - bgW;
    float downLim = getDownLimit() + bgH;
    float upLim = getUpLimit();

    sRailNodeData *base;

    bool updateX = true;
    bool updateY = true;

    if (stage->mCurrWorld == WORLD_2 && stage->mCurrCourse == STAGE_CASTLE && stage->mCurrFile == 0) {
        calcLoopAutoScroll();
        return;
    }

    if ((dActor_c::mExecStop & 8) == 0 && m_9008c == 0) {
        base = &file->mpRailNodes[ri->mNodeIdx];
        if (m_9008d != 0) {
            int idx;
            for (int i = 0; i < 999; i++) {
                idx = m_9007c;
                if (m_90009 == 0) {
                    if (mAutoscrolls[0].mPos.x > base[idx].mX) {
                        m_9007c++;
                    } else {
                        break;
                    }
                }
            }
        }
        m_9008d = 0;
        mVec3_c asPos;
        asPos.x = mAutoscrolls[0].mPos.x;
        asPos.y = mAutoscrolls[0].mPos.y;
        asPos.z = 0.0f;
        int tmp = m_9007c;
        int offset = m_90080;
        if (offset >= 999) {
            return;
        }
        mVec3_c bgThingVec;
        mVec3_c asCopy;
        mVec3_c someVec2;
        mVec3_c idk;
        mVec3_c someVec;
        bgThingVec.x = base[tmp].mX;
        bgThingVec.y = -(float) base[tmp].mY;
        bgThingVec.z = 0.0f;
        if (tmp > 0) {
            asCopy.x = (&base[tmp] - 1)->mX;
            asCopy.y = -(float) (&base[tmp] - 1)->mY;
            asCopy.z = 0.0f;
        } else {
            asCopy = asPos;
        }
        someVec = bgThingVec - asCopy;
        someVec.normalize();
        calcArg = base[tmp].mSpeed;
        calcArg2 = base[tmp].mAccel;
        someVec2 = bgThingVec - asPos;
        someVec2.normalize();
        float len = someVec2.xzLen();
        short ang1 = cM::atan2s(someVec2.y, len);
        short ang2 = cM::atan2s(someVec2.x, someVec2.z);
        if (m_90080 == 0 && m_9007c <= 1 || mAutoscrolls[0].m_15 != 0) {
            m_90088 = ang1;
            m_9008a = ang2;
        } else {
            sLib::addCalcAngle(&m_90088, ang1, 60, 250, 1);
            sLib::addCalcAngle(&m_9008a, ang2, 60, 250, 1);
        }
        idk.x = mAng(m_90088).cos() * mAng(m_9008a).sin();
        idk.y = mAng(m_90088).sin();
        idk.z = mAng(m_90088).cos() * mAng(m_9008a).cos();
        sLib::addCalc(&mAutoscrolls[0].m_0c, calcArg, 1.0f, calcArg2, 0.0001f);
        mAutoscrolls[0].mPos.x += idk.x * mAutoscrolls[0].m_0c;
        mAutoscrolls[0].mPos.y += idk.y * mAutoscrolls[0].m_0c;
        mAutoscrolls[0].mPos.z = 0.0f;
        float dist = mAutoscrolls[0].mPos.distTo(bgThingVec);
        bool cond3 = false;
        bool cond4 = false;
        if (mAutoscrolls[0].m_18 == 1) {
            cond3 = true;
        } else if (mAutoscrolls[0].m_18 == 2) {
            cond4 = true;
        }
        if ((
                cond4 || someVec.x == 0.0f ||
                (someVec.x > 0.0f && mAutoscrolls[0].mPos.x >= bgThingVec.x) ||
                (someVec.x <= 0.0f && (mAutoscrolls[0].mPos.x <= bgThingVec.x))
            ) &&
            (cond3 || someVec.y == 0.0f ||
                (someVec.y > 0.0f && mAutoscrolls[0].mPos.y >= bgThingVec.y) ||
                (someVec.y <= 0.0f && (mAutoscrolls[0].mPos.y <= bgThingVec.y)))) {
            m_9007c++;
            if (m_9007c >= ri->mCount) {
                switch (mAutoscrolls[0].m_17) {
                    case 0:
                        AutoScroll_stop();
                        break;
                    case 1:
                        m_9007c = mAutoscrolls[0].m_16;
                        m_90080++;
                        break;
                    default:
                        m_9007c = ri->mCount - 1;
                        m_90080 = 999;
                        break;
                }
                return;
            }
        }
        mSomeParameterPos = bgParam->mPos;
        mVec3_c asPosCopy;
        asPosCopy.x = mAutoscrolls[0].mPos.x;
        asPosCopy.y = mAutoscrolls[0].mPos.y;
        asPosCopy.z = mAutoscrolls[0].mPos.z;
        if (asPosCopy.x < leftLim) {
            asPosCopy.x = leftLim;
        } else if (asPosCopy.x > rightLim) {
            asPosCopy.x = rightLim;
        }
        if (asPosCopy.y < downLim) {
            asPosCopy.y = downLim;
        } else if (asPosCopy.y > upLim) {
            asPosCopy.y = upLim;
        }
        switch (mAutoscrolls[0].m_18) {
            case 0:
                updateX = true;
                updateY = true;
                break;
            case 1:
                updateX = true;
                updateY = false;
                break;
            case 2:
                updateX = false;
                updateY = true;
                break;
        }
        if (updateX) {
            rightLim = -999999.0f;
            for (int i = 0; i < 4; i++) {
                dAcPy_c *pl = daPyMng_c::getPlayer(i);
                if (pl != nullptr) {
                    upLim = pl->mPc.m_30.x;
                    if (upLim > rightLim) {
                        rightLim = upLim;
                    }
                }
            }
            mSomePos.x = asPosCopy.x;
        }
        if (updateY) {
            mSomePos.y = asPosCopy.y;
        }

        float lWidth = mVideo::l_rayoutWidthF;
        float lHeight = mVideo::l_rayoutHeightF;
        mDispScale = 1.0f / m_bg_p->getZoomTargetMin();
        mSomeSize.x = lWidth * (1.0f / mDispScale);
        mSomeSize.y = lHeight * (1.0f / mDispScale);
    }
}

void dBg_c::AutoScroll_start() {
    mAutoscrolls[0].mActive = true;
}

void dBg_c::AutoScroll_stop() {
    mAutoscrolls[0].mActive = false;
}

void dBg_c::calcScroll(const mVec3_c &pos, int param_2) {
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();

    float lHeight;
    float lWidth;

    lWidth = mVideo::getLayoutWidth();
    lHeight = mVideo::getLayoutHeight();

    if (m_bg_p->m_9095a == 0) {
        m_bg_p->getZoomTargetMax(); // unused return value

        if (mSomeScale > 0.0f) {
            dBg_c *bg = m_bg_p;
            mDispScale = 1.0f / bg->getZoomTargetMin() + dBgParameter_c::ms_Instance_p->getM34() * (1.0f / getSomeScale() - 1.0f / bg->getZoomTargetMin());
        }
        m_90018 = mDispScale;
        mMoreFloats5[1] = mDispScale;

        mSomeSize.set(
            lWidth * (1.0f / mDispScale),
            lHeight * (1.0f / mDispScale)
        );
        float width = mSomeSize.x;
        float halfWidth = width * 0.5f;

        float height = mSomeSize.y;

        float leftLimit = getLeftLimit();
        float rightLimit = getRightLimit() - width;
        float downLimit = getDownLimit() + height;
        float upLimit = getUpLimit();

        bool updateX = true;
        bool updateY = true;

        float maxLeft = getMaxLeftPos();

        mSomeParameterPos = bgParam->pos();

        float x = calcScrollPosX(getBounds4X(), pos.x, halfWidth);

        mPlayerPosY = pos.y;
        float y = calcScrollPosY(mPlayerPosY, getSomeSizeY(), mLookatRelated1[1]);

        float bounds40 = mLookatRelated1[0];
        float bounds41 = mLookatRelated1[1];

        if (dScStage_c::m_loopType != 2) {
            if (x < leftLimit) {
                x = leftLimit;
            } else if (x > rightLimit) {
                x = rightLimit;
            }
        } else {
            if (
                dScStage_c::m_instance->mCurrWorld == WORLD_2 &&
                dScStage_c::m_instance->mCurrCourse == STAGE_CASTLE &&
                dScStage_c::m_instance->mCurrFile == 0 &&
                m_90958 == 0
            ) {
                if (x < leftLimit) {
                    x = leftLimit;
                } else if (x > rightLimit) {
                    x = rightLimit;
                }
            }
        }
        if (y < downLimit) {
            y = downLimit;
        } else if (y > upLimit) {
            y = upLimit;
        }
        if (mAutoscrolls[0].mActive) {
            switch (mAutoscrolls[0].m_18) {
                case 0:
                    updateX = false;
                    updateY = false;
                    break;
                case 1:
                    updateX = false;
                    updateY = true;
                    break;
                case 2:
                    updateX = true;
                    updateY = false;
                    break;
            }
        }
        if (updateX) {
            mSomePos.x = x;
        }
        if (updateY) {
            if (
                getAreaUpLimitScroll() > -999999.0f &&
                dBgParameter_c::getInstance()->posY() <= getAreaUpLimitScroll() &&
                y > getAreaUpLimitScroll() &&
                dBg_isFlyPlayer() == 0
            ) {
                y = getAreaUpLimitScroll();
            }
            if (param_2 != 0 || getAreaUpLimitScroll() <= -999999.0f) {
                mSomePos.y = y;
            } else {
                sLib::chase(&mSomePos.y, y, 16.0f);
            }
        }
        if (mZoomTargetType == 1 || mZoomTargetType == 4) {
            float loopX = maxLeft + getLoopOffsetX() * 0.5f;
            loopX -= getSomeSizeX() * 0.5f;
            mSomePos.x = loopX;
        }
        if (mZoomTargetType == 6) {
            mSomePos.y = getD() + getSomeSizeY();
        }
        mLookatRelated1[0] = bounds40;
        mLookatRelated1[1] = bounds41;
        if (!mAutoscrolls[0].mActive) {
            mAutoscrolls[0].mPos.x = getSomePosX();
            mAutoscrolls[0].mPos.y = getSomePosY();
        }
        if (m_900a7 != 0) {
            float px = get_900acX();
            float py = get_900acY();
            float x = px - getSomeSizeX() * 0.5f;
            float y = py + getSomeSizeY();
            mSomePos.x = x;
            mSomePos.y = y;
        }
    }
    fn_8007ca90(&mSomeInfo1, m_90009, 1);
    fn_8007ca90(&mSomeInfo1, m_9000a, 1);
    if (m_bg_p->m_9095a == 0) {
        fn_8007cd70(&mSomeInfo2, &mSomeInfo1, 1);
    }
}

void dBg_c::calcMultiScroll(int arg1) {
    int scrollNum = daPyMng_c::getScrollNum();
    fn_8007ca90(&mSomeInfo1, m_90009, scrollNum);
    fn_8007ca90(&mSomeInfo1, m_9000a, scrollNum);
    if (m_bg_p->m_9095a == 0) {
        fn_8007cd70(&mSomeInfo2, &mSomeInfo1, arg1);
        (this->*mCallbackFunc)(&mSomeInfo2, arg1);
    }
}

void dBg_c::fn_8007ac40(const dBgSomeInfo_c *info, int arg1) {
    float lWidth = mVideo::getLayoutWidth();
    float lHeight = mVideo::getLayoutHeight();

    float copy_90018;
    float dVar12;
    float fVar25;
    float fVar28;

    float invScale = 1.0f / getDispScale();
    float zoom = 1.0f / getZoomDenom();

    float boundScale = 0.5f;
    float fVar14;

    // float bdr = info->mBounds.getW();
    // float bdu = info->mBounds.getH();
    // float bdw;
    // float bdh;
    // info->mBounds.getSize(bdw, bdh);
    // someTmp2 = bdw / lWidth;
    // someTmp = bdh / lHeight;
    float someTmp, someTmp2;
    someTmp2 = std::fabs(info->mBounds.getL() - info->mBounds.getR()) / lWidth;
    someTmp = std::fabs(info->mBounds.getD() - info->mBounds.getU()) / lHeight;

    float spL = m_bg_p->getZoomSpreadLine();
    float spL2 = m_bg_p->getZoomSpreadLine2();
    float shL = m_bg_p->getZoomShrinkLine();
    float shL2 = m_bg_p->getZoomShrinkLine2();
    float tgMin = m_bg_p->getZoomTargetMin();
    float tgMid = m_bg_p->getZoomTargetMid();
    float tgMax = m_bg_p->getZoomTargetMax();

    dScStage_c *stage = dScStage_c::m_instance;

    bool bVar7 = false;
    float scale;
    if (mZoomTargetType == 1) {
        scale = 1.2f;
    } else {
        scale = 0.9f;
    }
    someTmp *= scale;
    mVec2_c r = fn_8007bd40(info, zoom, scale);
    if (mZoomTargetType == 1) {
        r.x = r.y;
        someTmp2 = someTmp;
    } else {
        r.x = r.x;
    }
    if (mZoomTargetType >= 6 && mZoomTargetType <= 7) {
        r.y = r.x - 1.0f;
        someTmp = someTmp2;
    } else {
        r.y = r.y;
    }
    if (mZoomTargetType == 2) {
        if (mZoomTargetSubtype >= 5 && mZoomTargetSubtype <= 7 || mZoomTargetSubtype >= 1 && mZoomTargetSubtype <= 2) {
            if (invScale < m_bg_p->getZoomTargetMax() && someTmp2 > spL2) {
                someTmp2 = spL2;
            }
            if (!dBg_isFlyPlayer() && mU8s[2] == 0 && someTmp > spL2) {
                someTmp = spL2;
            }
        } else {
            if (invScale <= m_bg_p->getZoomTargetMid() && someTmp2 > spL) {
                someTmp2 = spL;
            }
            if (!dBg_isFlyPlayer() && mU8s[2] == 0 && someTmp > spL) {
                someTmp = spL;
            }
        }
    }
    if (mZoomTargetType == 0 && mZoomTargetSubtype == 10) {
        if (dBg_isCloudFlyPlayerMulti() != 1) {
            float tmp = shL2 - 0.01f;
            if (someTmp2 > tmp || m_9095b != 0) {
                someTmp2 = tmp;
            }
        } else {
            someTmp2 = spL2 + 0.01f;
        }
        someTmp = someTmp2 - 1.0f;
    }
    someTmp2 = MAX(someTmp2, someTmp);
    if ((daPyDemoMng_c::mspInstance->mFlags & 1) == 0) {
        switch (m_90024) {
            case 0:
                if (someTmp2 > spL) {
                    mMoreFloats5[0] = tgMid;
                    m_90024 = 1;
                } else {
                    mMoreFloats5[0] = tgMin;
                }
                break;
            case 1:
                if (someTmp2 > spL2) {
                    mMoreFloats5[0] = tgMax;
                    m_90024 = 2;
                } else if (someTmp2 < shL) {
                    bVar7 = true;
                    if (mZoomCounter > 120) {
                        mMoreFloats5[0] = tgMin;
                        m_90024 = 0;
                    }
                } else if (!(someTmp2 < spL)) {
                    mMoreFloats5[0] = tgMid;
                }
                break;
            case 2:
                if (someTmp2 < shL2) {
                    bVar7 = true;
                    if (mZoomCounter > 120) {
                        mMoreFloats5[0] = tgMid;
                        m_90024 = 1;
                    }
                } else if (!(someTmp2 < spL2)) {
                    mMoreFloats5[0] = tgMax;
                }
                break;
        }
        if (mMoreFloats5[0] == tgMax) {
            if (mMoreFloats5[2] != tgMid && m_90018 >= mMoreFloats5[1]) {
                mMoreFloats5[1] = m_90018;
            }
            mMoreFloats5[2] = tgMid;
        } else {
            mMoreFloats5[2] = tgMin;
        }
        if (bVar7) {
            mZoomCounter++;
        } else {
            mZoomCounter = 0;
        }
    } else {
        mMoreFloats5[0] = m_90018;
    }

    fVar28 = mMoreFloats5[0];
    fVar25 = m_90018;
    if (m_90018 < mMoreFloats5[0]) {
        fVar25 = 0.25f;
        float scale = 0.003f;
        float calcArg = 0.0015f;
        if (mZoomRelated != 0 && mZoomRelated != 8) {
            fVar25 = 1.0f;
            calcArg = 0.1f;
            scale = 1.0f;
        }
        float maxStep = calcZoomStep(someTmp2);
        sLib::addCalc(&mMoreFloats5[1], fVar28, fVar25, scale * maxStep, calcArg);
        if (mMoreFloats5[1] > m_90018) {
            if (std::fabs(fVar28 - m_90018) > 0.1f) {
                m_9001c = 90;
            }
            m_90018 = mMoreFloats5[1];
        }
    } else if (m_90018 > mMoreFloats5[0]) {
        fVar25 = 0.5f;
        float scale = 0.003f;
        float calcArg = 0.0015f;
        if (mZoomRelated != 0 && mZoomRelated != 8) {
            fVar25 = 1.0f;
            calcArg = 0.1f;
            scale = 1.0f;
        }
        float maxStep = calcZoomStep(someTmp2);
        if (m_9001c == 0) {
            sLib::addCalc(&m_90018, fVar28, fVar25, scale * maxStep, calcArg);
        }
        mMoreFloats5[1] = mMoreFloats5[2];
    } else {
        mMoreFloats5[1] = mMoreFloats5[2];
    }
    if (m_9001c != 0) {
        m_9001c--;
    }
    if (m_90018 > zoom) {
        m_90018 = zoom;
    }
    if (m_90018 < tgMin) {
        m_90018 = tgMin;
    } else if (m_90018 > tgMax) {
        m_90018 = tgMax;
    }
    copy_90018 = m_90018;
    float val = -(getDownLimit() - getUpLimit());
    if (val < m_90018 * mVideo::getLayoutHeight()) {
        copy_90018 = val / mVideo::getLayoutHeight();
        m_90018 = copy_90018;
    }
    if (getAreaUpLimitScroll() > -999999.0f) {
        float d = getD();
        d = -(d - getAreaUpLimitScroll()) / mVideo::getLayoutHeight();
        if (mU8s[2] == 0) {
            m_90964 = 1.0f;
        } else {
            sLib::addCalc(&m_90964, 0.0f, 0.5f, 0.01f, 0.01f);
        }
        copy_90018 += m_90964 * (d - copy_90018);
    }
    float psx = lWidth * copy_90018;
    float psy = lHeight * copy_90018;
    mPrevSomeSize.set(psx, psy);
    mDispScale = 1.0f / copy_90018;
    float f18 = psx * boundScale;
    float f19 = psy * boundScale;
    float tmpcalc = 0.0f;
    float ow = 0.0f;
    float mLP = getMaxLeftPos();
    float mRP = getMaxRightPos();
    float u = getU();
    float d = getD();
    tmpcalc = (info->mBounds.getU() + info->mBounds.getD()) * 0.5f;
    ow = (info->mBounds.getR() + info->mBounds.getL()) * 0.5f;
    float x123 = ow - f18;
    float x234 = ow + f18;
    float cpy = ow;
    if (dScStage_c::m_loopType != 2) {
        if (x123 < mLP) {
            cpy = ow + (mLP - x123);
        } else if (x234 > mRP) {
            cpy = ow - (x234 - mRP);
        }
    }
    float w = cpy - f18;
    if (mZoomTargetType == 1 || mZoomTargetType == 4) {
        w = mLP + getLoopOffsetX() * 0.5f;
        w -= getPrevSomeSizeX() * 0.5f;
        if (
            dScStage_c::m_instance->mCurrWorld == 11 &&
            dScStage_c::m_instance->mCurrCourse == 65 &&
            dScStage_c::m_instance->mCurrFile == 1
        ) {
            w -= 48.0f;
        }
    }
    bool check = false;
    if (mZoomTargetType != 1 && mZoomTargetType != 4 && fn_8007bc40(info, copy_90018)) {
        fn_8007ba70(info);
        check = true;
    }
    if (dScStage_c::m_loopType != 2) {
        mLP = getLeftLimit();
        mRP = getRightLimit() - getPrevSomeSizeX();
        if (w < mLP) {
            w = mLP;
        } else if (w > mRP) {
            w = mRP;
        }
    }
    if (!check && dScStage_c::m_loopType != 1) {
        mPrevSomePos.x = w;
    }
    float unused;
    float a = tmpcalc + f19;
    float b = tmpcalc - f19;
    if (a > u) {
        unused = 0.0f;
    } else if (b > d) {
        unused = 1.0f;
    }
    u8 iVar9 = 0;
    float fnres = fn_8007bbf0(info);
    if (fnres < mPrevSomePos.y && (m_90009 == 3 || m_9000a == 3)) {
        boundScale = fnres;
        iVar9 |= 0x10;
    }
    float fnres2 = fn_8007bba0(info);
    if (fnres2 > mPrevSomePos.y) {
        if (m_90009 == 1 || m_9000a == 1) {
            iVar9 = 1;
            boundScale = fnres2;
        } else if (m_9000a == 3 && (iVar9 & 0x10) == 0) {
            int rounded = fnres2 - mPrevSomePos.y;
            mLookatRelated2[3] = rounded;
        }
    }
    float unused2;
    if (iVar9 != 0) {
        if (iVar9 != 17) {
            if ((m_90009 == 1 || m_9000a == 1)) {
                if (iVar9 & 0x10) {
                    unused2 = 0.0f;
                }
            } else if (iVar9 & 0x1) {
                unused2 = 0.0f;
            }
        } else if (m_90009 == 1 || m_9000a == 1) {
            boundScale = fnres2;
        }
    }
    if (iVar9 != 0) {
        if ((int) boundScale < (int) getPrevSomePosY()) {
            float diff = getPrevSomePosY() - boundScale;
            if (diff < 16.0f) {
                mMoreFloats5[3] -= diff;
            } else {
                mMoreFloats5[3] -= 16.0f;
            }
        } else if ((int) boundScale > (int) getPrevSomePosY()) {
            float diff = boundScale - getPrevSomePosY();
            if (diff < 16.0f) {
                mMoreFloats5[3] += diff;
            } else {
                mMoreFloats5[3] += 16.0f;
            }
        }
    }
    float up = info->mBounds.getU();
    float down = info->mBounds.getD();
    if (up > getPrevSomePosY() + 32.0f) {
        up = getPrevSomePosY() + 32.0f;
    }
    if (down < getPrevSomePosY() - getPrevSomeSizeY() - 32.0f) {
        down = getPrevSomePosY() - getPrevSomeSizeY() - 32.0f;
    }
    float fVar17;
    float tmp123123 = (up + down) * 0.5f;
    dVar12 = mMoreFloats5[3] + lHeight * 0.5f * (copy_90018 - 1.0f);
    fVar17 = dVar12;
    calcLookatOffsLimit();

    float x = 1.0f + (1.0f / getDispScale() - m_bg_p->getZoomTargetMin()) * 0.5f;
    float fVar26 = getPrevSomePosY() - mLookatRelated2[0] * x;
    float fVar27 = getPrevSomePosY() - getPrevSomeSizeY() + mLookatRelated2[1] * x;

    if (fVar26 < getPrevCenterY() + 16.0f) {
        fVar26 = getPrevCenterY() + 16.0f;
    }
    if (fVar27 > getPrevCenterY() - 16.0f) {
        fVar27 = getPrevCenterY() - 16.0f;
    }
    if (tmp123123 > fVar26) {
        mMoreFloats5[4] = mMoreFloats5[4] + (tmp123123 - fVar26);
    } else if (tmp123123 < fVar27) {
        mMoreFloats5[4] = mMoreFloats5[4] - (fVar27 - tmp123123);
    }

    dVar12 += mMoreFloats5[4];
    mMoreFloats6[0] = dVar12;

    float tmp27 = mMoreFloats6[0] - lHeight * copy_90018;
    if (mMoreFloats6[0] > u) {
        mMoreFloats6[0] -= dVar12 - u;
        mMoreFloats5[4] -= dVar12 - u;
    } else if (tmp27 < d) {
        mMoreFloats6[0] += d - tmp27;
        mMoreFloats5[4] += d - tmp27;
    }

    mU8s[2] = 0;

    fVar14 = mMoreFloats6[0];
    if (getAreaUpLimitScroll() > -999999.0f) {
        if (dBgParameter_c::ms_Instance_p->yStart() <= getAreaUpLimitScroll()) {
            if (fVar14 > getAreaUpLimitScroll()) {
                dVar12 = -(getD() - getAreaUpLimitScroll()) / mVideo::getLayoutHeight();
                if (!dBg_isFlyPlayer() && dVar12 >= copy_90018) {
                    fVar14 = getAreaUpLimitScroll();
                }
            }
        } else {
            mU8s[2] = 1;
        }
    }

    float lowerBound = getDownLimit() + getPrevSomeSizeY();
    float upperBound = getUpLimit();
    if (fVar14 < lowerBound) {
        mMoreFloats5[4] += lowerBound - fVar14;
        fVar14 = lowerBound;
    } else if (fVar14 > upperBound) {
        mMoreFloats5[4] -= fVar14 - upperBound;
        fVar14 = upperBound;
    }

    if (mZoomTargetType == 6) {
        mMoreFloats5[4] = 0.0f;
        fVar14 = lowerBound;
    }

    if (m_9095c == 0) {
        if ((stage->mCurrCourse != STAGE_AIRSHIP || stage->mCurrGotoNo != 2) && stage->mCurrCourse != STAGE_CASTLE) {
            fVar14 = m_90960;
            mMoreFloats5[4] = m_90960 - fVar17;
        }
        m_9095c = 1;
    }

    if (arg1 != 0 || getAreaUpLimitScroll() <= -999999.0f) {
        mPrevSomePos.y = fVar14;
    } else {
        sLib::chase(&mPrevSomePos.y, fVar14, 16.0f);
    }

    if (m_900a7 != 0) {
        float px = get_900acX();
        float py = get_900acY();
        float x = px - getPrevSomeSizeX() * 0.5f;
        float y = py + getPrevSomeSizeY();
        mPrevSomePos.x = x;
        mPrevSomePos.y = y;
    }

    if (!mAutoscrolls[0].mActive) {
        mAutoscrolls[0].mPos.x = getPrevSomePosX();
        mAutoscrolls[0].mPos.y = getPrevSomePosY();
    }
}

struct stack_struct_s {
    float x;
    float padding[2];
    float y;
    float padding2;
};

void dBg_c::fn_8007ba70(const dBgSomeInfo_c *info) {
    stack_struct_s thing;
    thing.y = info->mBounds.mRight;
    thing.x = info->mBounds.mLeft;
    float fVar4;
    float smth = thing.y;
    float w = mPrevSomeSize.x;
    if (m_90009 == 2 || m_9000a == 2) {
        fVar4 = 112.0f - dBgParameter_c::ms_Instance_p->getM78();
        smth = thing.x;
    } else {
        fVar4 = w - (112.0f - dBgParameter_c::ms_Instance_p->getM78());
    }
    float diff = (smth - fVar4) - mPrevSomePos.x;
    float tmp = smth - fVar4;
    if (diff > 6.0f) {
        tmp = mPrevSomePos.x + 6.0f;
    } else if (diff < -6.0f) {
        tmp = mPrevSomePos.x - 6.0f;
    }
    float ll = getLeftLimit();
    float d = getRightLimit() - w;
    if (dScStage_c::m_loopType != 2) {
        if (tmp < ll) {
            tmp = ll;
        } else if (tmp > d) {
            tmp = d;
        }
    }
    mPrevSomePos.x = tmp;
}

float dBg_c::fn_8007bba0(const dBgSomeInfo_c *info) {
    float offset = 64.0f;
    float res = info->mBounds.mUp + offset;

    float diff = res - mPrevSomePos.y;
    if (diff < -6.0f) {
        res = mPrevSomePos.y - 6.0f;
    }

    if (res > mULimit) {
        res = mULimit;
    }

    return res;
}

float dBg_c::fn_8007bbf0(const dBgSomeInfo_c *info) {
    float sizeY = dBgParameter_c::getInstance()->ySize();

    float prevPos = mPrevSomePos.y;
    float actualSize = sizeY - 32.0f;

    float res = info->mBounds.mDown + actualSize;
    float diff = res - prevPos;
    if (diff > 6.0f) {
        res = prevPos + 6.0f;
    }

    if (res < sizeY + mDLimit) {
        res = sizeY + mDLimit;
    }

    return res;
}

bool dBg_c::fn_8007bc40(const dBgSomeInfo_c *info, float f) {
    float fVar1 = info->mBounds.getL();
    float fVar2 = info->mBounds.getR();
    float ll = getLeftLimit();
    float rl = getRightLimit();

    dBgParameter_c *bgParam = dBgParameter_c::getInstance();

    float fVar3 = 112.0f - bgParam->getM78();
    float fVar4 = fVar3;
    if (fVar1 < ll + fVar4) {
        fVar3 = fVar1 - ll;
    }
    float fVar5 = 112.0f - bgParam->getM78();
    if (fVar2 > rl - fVar5) {
        fVar4 = rl - fVar2;
    }
    if (info->mBounds.getW() > f * mVideo::getLayoutWidth() - (fVar3 + fVar4)) {
        return true;
    } else {
        return false;
    }
}

mVec2_c dBg_c::fn_8007bd40(const dBgSomeInfo_c *info, float f1, float f2) {
    mVec2_c result(1.0f, 1.0f);

    float layoutWidth = mVideo::getLayoutWidth();
    float layoutHeight = mVideo::getLayoutHeight();

    float ll = getLeftLimit();
    float rl = getRightLimit();
    float uLim = getUpLimit();
    float dLim = getDownLimit();

    float tmpLeft = info->mBounds.getL() - 112.0f;
    float tmpRight = info->mBounds.getR() + 112.0f;
    float offsX1 = 112.0f;
    float offsX2 = 112.0f;
    if (tmpLeft < ll) {
        offsX1 = info->mBounds.getL() - ll;
    }
    if (tmpRight > rl) {
        offsX2 = rl - info->mBounds.getR();
    }

    float baseX = info->mBounds.getW();
    float resX = (offsX1 + baseX + offsX2) / layoutWidth;
    if (resX < 1.0f) {
        resX = 1.0f;
    } else if (resX > f1) {
        resX = f1;
    }

    float tmpUp = info->mBounds.getU() + 88.0f;
    float tmpDown = info->mBounds.getD() - 80.0f;
    float offsY1 = 88.0f;
    float offsY2 = 80.0f;
    if (tmpUp > uLim) {
        offsY1 = uLim - info->mBounds.getU();
    }
    if (tmpDown < dLim) {
        offsY2 = info->mBounds.getD() - dLim;
    }

    float baseY = info->mBounds.getH();
    float tmp = offsY1 + baseY + offsY2;
    float resY = tmp * f2 / layoutHeight;
    if (resY < 1.0f) {
        resY = 1.0f;
    } else if (resY > f1) {
        resY = f1;
    }
    result.x = resX;
    result.y = resY;

    return result;
}

void dBg_c::initScroll() {
    dScStage_c *stage = dScStage_c::m_instance;
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();

    float playerBoundL = 1e6f;
    float playerBoundR = -1e6f;
    float playerBoundU = -1e6f;
    float playerBoundD = 1e6f;

    for (int i = 0; i < 4; i++) {
        mVec3_c pos = daPyMng_c::getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
        float x = pos.x;
        float y = pos.y;
        if (x < playerBoundL) {
            playerBoundL = x;
        }
        if (x > playerBoundR) {
            playerBoundR = x;
        }
        if (y > playerBoundU) {
            playerBoundU = y;
        }
        if (y < playerBoundD) {
            playerBoundD = y;
        }
    }
    mSomeInfo2.mBounds.mLeft = playerBoundL;
    mSomeInfo2.mBounds.mRight = playerBoundR;
    mSomeInfo2.mBounds.mUp = playerBoundU;
    mSomeInfo2.mBounds.mDown = playerBoundD;
    mSomeInfo1.mBounds.mLeft = playerBoundL;
    mSomeInfo1.mBounds.mRight = playerBoundR;
    mSomeInfo1.mBounds.mUp = playerBoundU;
    mSomeInfo1.mBounds.mDown = playerBoundD;
    mIdkI = 0;
    mIdkF[0] = 0.0f;
    mIdkF[1] = 0.0f;
    mIdkF[2] = 0.0f;
    mIdkF[3] = 0.0f;
    mVec3_c plPos = daPyMng_c::getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
    mPlayerPosY = plPos.y;
    mLookatRelated2[0] = 80.0f;
    mLookatRelated2[1] = 72.0f;
    mLookatRelated2[3] = 0.0f;
    calcLookatOffs();
    if (stage->mCurrWorld == WORLD_8 && stage->mCurrCourse == STAGE_7) {
        mLookatRelated1[1] += 4.0f;
    }
    calcScroll(plPos, 1);

    mPrevSomePos.x = getSomePosX();
    mPrevSomePos.y = getSomePosY();
    bgParam->mPos.x = getSomePosX();
    bgParam->mPos.y = getSomePosY();

    m_90960 = getSomePosY();

    mPrevSomeSize.x = getSomeSizeX();
    mPrevSomeSize.y = getSomeSizeY();
    bgParam->mSize.x = getSomeSizeX();
    bgParam->mSize.y = getSomeSizeY();

    bgParam->mCenter.x = bgParam->xStart() + bgParam->xSize() * 0.5f;
    bgParam->mCenter.y = bgParam->yStart() - bgParam->ySize() * 0.5f;

    mU8s[3] = 0;
    mU8s[4] = 0;
    mU8s[5] = 0;

    if (!daPyMng_c::isSingleScroll()) {
        mMoreFloats5[3] = mSomePos.y;
    }
    m_9001c = 0;
    m_90018 = 1.0f;
    m_90024 = 0;
    mMoreFloats5[0] = -1.0f;
    mMoreFloats5[1] = 1.0f;
    mMoreFloats5[2] = 1.0f;
    mMoreFloats5[4] = 0.0f;
    mSomeParameterPos.x = dBgParameter_c::ms_Instance_p->xStart();
    mSomeParameterPos.y = dBgParameter_c::ms_Instance_p->yStart();

    dBgScrollLimit_c zeroLimit;
    zeroLimit.mL = 0.0f;
    zeroLimit.mR = 0.0f;
    zeroLimit.mU = 0.0f;
    zeroLimit.mD = 0.0f;
    zeroLimit.mL2 = 0.0f;
    zeroLimit.mR2 = 0.0f;
    zeroLimit.mU2 = 0.0f;
    zeroLimit.mD2 = 0.0f;
    zeroLimit.mL3 = 0.0f;
    zeroLimit.mR3 = 0.0f;
    zeroLimit.mU3 = 0.0f;
    zeroLimit.mD3 = 0.0f;
    zeroLimit.mL4 = 0.0f;
    zeroLimit.mR4 = 0.0f;
    zeroLimit.mU4 = 0.0f;
    zeroLimit.mD4 = 0.0f;
    zeroLimit.mFlags = 0;

    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 16; k++) {
                mScrLimit[i][j][k] = zeroLimit;
            }
        }
    }

    dBgSubstruct2_c emptySubstruct2;
    emptySubstruct2.mFloat1 = 0.0f;
    emptySubstruct2.mFloat2 = 0.0f;
    emptySubstruct2.mFloat3 = 0.0f;
    emptySubstruct2.mFloat4 = 0.0f;
    emptySubstruct2.mU8_1 = 99;
    emptySubstruct2.mU8_2 = 0;
    emptySubstruct2.mU8_3 = 0;

    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 20; j++) {
            mData2[i][j] = emptySubstruct2;
        }
    }

    dBgAnimObj_c animObj;
    animObj.mX = 0.0f;
    animObj.mY = 0.0f;
    animObj.mType = -1;

    mGrassCount = 0;
    mFlowerCount = 0;

    for (int i = 0; i < 100; i++) {
        mGrass[i] = animObj;
    }

    for (int i = 0; i < 100; i++) {
        mFlowers[i] = animObj;
    }

    mZoomWeight = 0.0f;
    mZoomRelated = 0;
    m_900a5 = 0;
    m_900a6 = 0;
    m_900a7 = 0;
    m_900a8 = 0;
    m_900ac.set(0.0f, 0.0f);
    m_900b8.set(0.0f, 0.0f);

    for (int i = 0; i < 20; i++) {
        mWaveX[i] = 0.0f;
        mWaveType[i] = 0;
        mWaveActive[i] = false;
    }

    for (int i = 0; i < 200; i++) {
        mBubbleX[i] = 0.0f;
        mBubbleY[i] = 0.0f;
        mBubbleType[i] = 0;
        mBubbleType2[i] = 0;
    }

    m_90958 = 0;
    m_9095a = 0;
    m_9095b = 0;
    m_90964 = 1.0f;
}

float dBg_c::fn_8007c7d0(float x) {
    float loopOffset = getLoopOffsetX();

    if (dScStage_c::m_loopType == 2) {
        if (dBgParameter_c::ms_Instance_p->xStart() < getMaxLeftPos()) {
            float midPos = getMaxLeftPos() + (getMaxRightPos() - getMaxLeftPos()) * 0.5f;
            float xSize = dBgParameter_c::ms_Instance_p->xSize();
            float xStart = dBgParameter_c::ms_Instance_p->xStart();
            float xLeft = getMaxLeftPos();
            xLeft += xSize;
            if (xStart > xLeft && x > midPos) {
                x -= loopOffset;
            }
        } else if (dBgParameter_c::ms_Instance_p->xStart() > getMaxRightPos() - dBgParameter_c::ms_Instance_p->xSize()) {
            float midPos = getMaxLeftPos() + (getMaxRightPos() - getMaxLeftPos()) * 0.5f;
            float xStart = dBgParameter_c::ms_Instance_p->xStart();
            if (xStart < getMaxRightPos() && x < midPos) {
                x += loopOffset;
            }
        }
    }

    return x;
}

bool isRightPlayer(dAcPy_c *pl1, dAcPy_c *pl2) {
    float p1 = dBg_c::m_bg_p->fn_8007c7d0(pl1->mPc.m_30.x);
    float p2 = dBg_c::m_bg_p->fn_8007c7d0(pl2->mPc.m_30.x);
    return p1 > p2;
}

bool isLeftPlayer(dAcPy_c *pl1, dAcPy_c *pl2) {
    float p1 = dBg_c::m_bg_p->fn_8007c7d0(pl1->mPc.m_30.x);
    float p2 = dBg_c::m_bg_p->fn_8007c7d0(pl2->mPc.m_30.x);
    return p1 < p2;
}

bool isUpPlayer(dAcPy_c *pl1, dAcPy_c *pl2) {
    return pl1->mPc.m_30.y > pl2->mPc.m_30.y;
}

bool isDownPlayer(dAcPy_c *pl1, dAcPy_c *pl2) {
    return pl1->mPc.m_30.y < pl2->mPc.m_30.y;
}

void swap(dAcPy_c **pl1, dAcPy_c **pl2) {
    dAcPy_c *tmp = *pl1;
    *pl1 = *pl2;
    *pl2 = tmp;
}

void dBg_c::fn_8007ca90(dBgSomeInfo_c *info, int i1, int i2) {
    typedef bool (*CompareFunc)(dAcPy_c *, dAcPy_c *);
    static const CompareFunc compareFuncs[4] = {
        &isRightPlayer,
        &isUpPlayer,
        &isLeftPlayer,
        &isDownPlayer
    };
    dAcPy_c *pls[4];
    int count2 = 0;
    int count = 0;
    for (int i = 0; i < 4; i++) {
        dAcPy_c *pl = daPyMng_c::getPlayer(i);
        pls[i] = pl;
        if (pl != nullptr) {
            if (pl->mScrollMode == dAcPy_c::SCROLL_MODE_NO_AFFECT) {
                pls[i] = nullptr;
            }
            if (pl->mScrollMode == dAcPy_c::SCROLL_MODE_DEATH) {
                count++;
            }
        }
        if (pls[i] != nullptr) {
            count2++;
        }
        if (m_90009 == 1 && pl != nullptr && pl->mScrollMode == dAcPy_c::SCROLL_MODE_DEATH) {
            pls[i] = nullptr;
        }
    }
    info->m_30 = count2;
    if (count2 <= count) {
        m_bg_p->m_9095a = 1;
        return;
    }

    m_bg_p->m_9095a = 0;
    // sort players
    for (int i = 0; i < PLAYER_COUNT - 1; i++) {
        for (int j = i + 1; j < PLAYER_COUNT; j++) {
            dAcPy_c *pl1 = pls[j];
            dAcPy_c *pl2 = pls[i];
            if (pls[j] == nullptr) {
                continue;
            }
            if (pls[i] == nullptr) {
                swap(&pls[i], &pls[j]);
            } else if (compareFuncs[i1 & 0xFF](pl1, pl2)) {
                swap(&pls[i], &pls[j]);
            }
        }
    }
    dAcPy_c *pl2;
    dAcPy_c *pl1;
    pl1 = pls[0];
    pl2 = pls[i2 - 1];
    switch (i1) {
        case 0:
            if (pl1 != nullptr) {
                info->m_14 = pl1;
                info->mBounds.mRight = fn_8007c7d0(pl1->mPc.m_30.x);
                info->m_24 = pl1->mPlayerType;
            }
            if (pls[i2 - 1] != nullptr) {
                info->m_10 = pls[i2 - 1];
                info->mBounds.mLeft = fn_8007c7d0(pl2->mPc.m_30.x);
                info->m_20 = pl2->mPlayerType;
            }
            break;
        case 2:
            if (pl2 != nullptr) {
                info->m_14 = pl2;
                info->mBounds.mRight = fn_8007c7d0(pl2->mPc.m_30.x);
                info->m_24 = pl2->mPlayerType;
            }
            if (pls[0] != nullptr) {
                info->m_10 = pls[0];
                info->mBounds.mLeft = fn_8007c7d0(pl1->mPc.m_30.x);
                info->m_20 = pl1->mPlayerType;
            }
            break;
        case 1:
            if (pl1 != nullptr) {
                info->m_18 = pl1;
                info->mBounds.mUp = pl1->mPc.m_30.y;
                info->m_28 = pl1->mPlayerType;
            }
            if (pls[i2 - 1] != nullptr) {
                info->m_1c = pls[i2 - 1];
                info->mBounds.mDown = pl2->mPc.m_30.y;
                info->m_2c = pl2->mPlayerType;
            }
            break;
        case 3:
            if (pl2 != nullptr) {
                info->m_18 = pl2;
                info->mBounds.mUp = pl2->mPc.m_30.y;
                info->m_28 = pl2->mPlayerType;
            }
            if (pls[0] != nullptr) {
                info->m_1c = pls[0];
                info->mBounds.mDown = pl1->mPc.m_30.y;
                info->m_2c = pl1->mPlayerType;
            }
            break;
    }
}

void dBg_c::fn_8007cd70(dBgSomeInfo_c *info1, dBgSomeInfo_c *info2, int i1) {
    float f23;
    float fVar7;
    float fVar6;
    float fVar5;
    float tmp1;
    float tmp2;
    float f22;
    float f21;
    float calcScale;
    float fVar12;
    float fVar13;
    float f17;
    float calcArg1;
    float calcArg2;
    float calcArg3;
    float w1;
    float h1;
    float w2;
    float h2;
    float dw;
    float dh;
    float len;
    float sx;
    float sy;
    float px;
    float py;
    bool cond;
    bool cond2;
    dBgParameter_c *bgParam2 = dBgParameter_c::getInstance();
    px = bgParam2->mPos.x;
    py = bgParam2->mPos.y;
    sx = bgParam2->mSize.x;
    sy = bgParam2->mSize.y;
    cond2 = false;
    if ((dActor_c::mExecStop & 2) != 0) {
        return;
    }
    if (i1 != 0 || dScStage_c::m_exeFrame < 10) {
        info1->m_20 = info2->m_20;
        info1->m_24 = info2->m_24;
        info1->m_28 = info2->m_28;
        info1->m_2c = info2->m_2c;
        info1->m_30 = info2->m_30;
    }
    if (
        info1->m_30 != info2->m_30 &&
        (info1->m_20 != info2->m_20 ||
            info1->m_24 != info2->m_24 ||
            info1->m_28 != info2->m_28 ||
            info1->m_2c != info2->m_2c)
    ) {
        cond2 = true;
    }
    cond = false;
    float fVar4 = 32.0f;
    bool bVar14 = false;
    info1->m_20 = info2->m_20;
    info1->m_24 = info2->m_24;
    info1->m_28 = info2->m_28;
    info1->m_2c = info2->m_2c;
    info1->m_30 = info2->m_30;
    float bl = info1->mBounds.getL();
    float l = info2->mBounds.getL();
    float br = info1->mBounds.getR();
    float r = info2->mBounds.getR();
    float bu = info1->mBounds.getU();
    float u = info2->mBounds.getU();
    float bd = info1->mBounds.getD();
    float d = info2->mBounds.getD();
    float tmpx = (bl + br) * 0.5f;
    float tmpy = (bu + bd) * 0.5f;
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();
    dScStage_c *stage = dScStage_c::getInstance();
    if (l < px) {
        l = px;
    }
    if (r > px + sx) {
        r = px + sx;
    }
    if (u > py) {
        u = py;
    }
    if (d < py - sy) {
        d = py - sy;
    }
    if (dScStage_c::m_loopType == 2 || i1 == 1) {
        info1->mBounds.mRight = r;
        info1->mBounds.mLeft = l + 8.0f;
        info1->mBounds.mUp = u;
        info1->mBounds.mDown = d;
    } else {
        if (m_90009 == 3) {
            fVar4 = 80.0f;
        }
        if (u > bu && u > py - fVar4 || d < bd && d < fVar4 + (py - sy)) {
            cond = true;
        }
        w1 = (info1->mBounds.getR() + info1->mBounds.getL()) * 0.5f;
        h1 = (info1->mBounds.getU() + info1->mBounds.getD()) * 0.5f;
        w2 = (info2->mBounds.getR() + info2->mBounds.getL()) * 0.5f;
        h2 = (info2->mBounds.getU() + info2->mBounds.getD()) * 0.5f;
        len = sqrt((w2 - w1) * (w2 - w1) + (h2 - h1) * (h2 - h1));
        if (len != 0.0f) {
            dw = (w2 - w1) / len;
            dh = (h2 - h1) / len;
        } else {
            dw = 1.0f;
            dh = 1.0f;
        }
        calcScale = 0.5f;
        fVar5 = std::fabs(dw);
        fVar6 = std::fabs(dh);
        fVar12 = 6.0f * fVar5;
        fVar13 = std::fabs(dh) * 12.0f;
        if (stage->mCurrWorld == WORLD_8 && stage->mCurrCourse == STAGE_7 || cond) {
            f23 = 0.5f;
            fVar7 = 0.5f;
            fVar5 = 6.0f * fVar5;
            f21 = 6.0f * fVar6;
        } else {
            f21 = 2.0f * fVar6;
            f23 = 0.2f;
            fVar7 = 0.5f;
        }

        f17 = 0.0f;
        calcArg1 = 0.1f;
        calcArg2 = 0.005f;
        calcArg3 = 0.0001f;
        if (cond2) {
            mIdkI = 120;
            mIdkF[0] = 1.0f;
            mIdkF[1] = 1.0f;
            mIdkF[2] = 1.0f;
            mIdkF[3] = 1.0f;
        }
        if (mIdkI != 0) {
            mIdkI--;
            f17 = 1.0f;
        }

        if (l < bl) {
            sLib::addCalc(&mIdkF[0], 0.0f, calcArg1, calcArg2, calcArg3);
        } else if (l > bgParam->xStart() + bgParam->xSize() * 0.5f) {
            sLib::addCalc(&mIdkF[0], 0.0f, calcArg1, calcArg2, calcArg3);
        } else {
            sLib::addCalc(&mIdkF[0], f17, calcArg1, calcArg2, calcArg3);
        }
        tmp1 = mIdkF[0] * (f23 - calcScale) + calcScale;
        tmp2 = fVar12 + mIdkF[0] * (fVar5 - fVar12);
        sLib::addCalc(&bl, l, tmp1, tmp2, 0.1f);

        if (r > br) {
            sLib::addCalc(&mIdkF[1], 0.0f, calcArg1, calcArg2, calcArg3);
        } else if (r < bgParam->xStart() + bgParam->xSize() * 0.5f) {
            sLib::addCalc(&mIdkF[1], 0.0f, calcArg1, calcArg2, calcArg3);
        } else {
            sLib::addCalc(&mIdkF[1], f17, calcArg1, calcArg2, calcArg3);
        }
        tmp1 = mIdkF[1] * (f23 - calcScale) + calcScale;
        tmp2 = fVar12 + mIdkF[1] * (fVar5 - fVar12);
        sLib::addCalc(&br, r, tmp1, tmp2, 0.1f);

        if (u > bu) {
            sLib::addCalc(&mIdkF[2], 0.0f, calcArg1, calcArg2, calcArg3);
        } else if (u < bgParam->yStart() - bgParam->ySize() * 0.5f) {
            sLib::addCalc(&mIdkF[2], 0.0f, calcArg1, calcArg2, calcArg3);
        } else {
            sLib::addCalc(&mIdkF[2], f17, calcArg1, calcArg2, calcArg3);
        }
        tmp1 = mIdkF[2] * (fVar7 - calcScale) + calcScale;
        tmp2 = fVar13 + mIdkF[2] * (f21 - fVar13);
        sLib::addCalc(&bu, u, tmp1, tmp2, 0.1f);

        if (d < bd) {
            sLib::addCalc(&mIdkF[3], 0.0f, calcArg1, calcArg2, calcArg3);
        } else if (d > bgParam->yStart() - bgParam->ySize() * 0.5f) {
            sLib::addCalc(&mIdkF[3], 0.0f, calcArg1, calcArg2, calcArg3);
        } else {
            sLib::addCalc(&mIdkF[3], f17, calcArg1, calcArg2, calcArg3);
        }
        tmp1 = mIdkF[3] * (fVar7 - calcScale) + calcScale;
        tmp2 = fVar13 + mIdkF[3] * (f21 - fVar13);
        sLib::addCalc(&bd, d, tmp1, tmp2, 0.1f);

        info1->mBounds.mLeft = bl;
        info1->mBounds.mRight = br;
        info1->mBounds.mUp = bu;
        info1->mBounds.mDown = bd;
    }
    float r2 = info1->mBounds.mRight;
    float l2 = info1->mBounds.mLeft;
    float d2 = info1->mBounds.mDown;
    float u2 = info1->mBounds.mUp;
    float h_lr = (l2 + r2) * 0.5f;
    float h_ud = (u2 + d2) * 0.5f;
    if (px <= m_bg_p->getLeftLimit() || px + sx >= m_bg_p->getRightLimit()) {
        m_bg_p->m_900b8.x = 0.0f;
    } else {
        m_bg_p->m_900b8.x = h_lr - tmpx;
    }
    if (py >= m_bg_p->getUpLimit() || py - sy <= m_bg_p->getDownLimit()) {
        m_bg_p->m_900b8.y = 0.0f;
    } else {
        m_bg_p->m_900b8.y = h_ud - tmpy;
    }
}

u8 dBg_c::freeUpScrollLimit(const dBgScrollLimit_c &scrollLimit, int group, int area) {
    dBgScrollLimit_c *base = mScrLimit[area][group];
    dBgScrollLimit_c *currSL;

    u8 idx = 0;
    for (; idx < 16; idx++) {
        currSL = &base[idx];
        if (currSL->mR2 >= scrollLimit.mR2) {
            break;
        }
    }
    if (idx >= 16) {
        idx = 0;
    }

    u8 curr = 15;
    for (u32 i = idx; i != 15; i++) {
        dBgScrollLimit_c *c = &mScrLimit[area][group][curr];
        curr--;
        dBgScrollLimit_c *n = &mScrLimit[area][group][curr];
        *c = *n;
        currSL = n;
    }

    currSL->mL = 0.0f;
    currSL->mR = 0.0f;
    currSL->mU = 0.0f;
    currSL->mD = 0.0f;
    currSL->mL2 = 0.0f;
    currSL->mR2 = 0.0f;
    currSL->mU2 = 0.0f;
    currSL->mD2 = 0.0f;
    currSL->mL3 = 0.0f;
    currSL->mR3 = 0.0f;
    currSL->mU3 = 0.0f;
    currSL->mD3 = 0.0f;
    currSL->mFlags = 0;

    return idx;
}

u8 dBg_c::freeUpScrollLimit2(const dBgScrollLimit_c &scrollLimit, int group, int area) {
    dBgScrollLimit_c *base = mScrLimit[area][group];
    dBgScrollLimit_c *currSL;

    u8 idx = 0;
    for (; idx < 16; idx++) {
        currSL = &base[idx];
        if (currSL->mD3 >= scrollLimit.mD3) {
            break;
        }
    }
    if (idx >= 16) {
        idx = 0;
    }

    u8 curr = 15;
    for (u32 i = idx; i != 15; i++) {
        dBgScrollLimit_c *c = &mScrLimit[area][group][curr];
        curr--;
        dBgScrollLimit_c *n = &mScrLimit[area][group][curr];
        *c = *n;
        currSL = n;
    }

    currSL->mL = 0.0f;
    currSL->mR = 0.0f;
    currSL->mU = 0.0f;
    currSL->mD = 0.0f;
    currSL->mL2 = 0.0f;
    currSL->mR2 = 0.0f;
    currSL->mU2 = 0.0f;
    currSL->mD2 = 0.0f;
    currSL->mL3 = 0.0f;
    currSL->mR3 = 0.0f;
    currSL->mU3 = 0.0f;
    currSL->mD3 = 0.0f;
    currSL->mFlags = 0;

    return idx;
}

void dBg_c::setScrollLimit(dBgScrollLimit_c *scrollLimit, int areaNo, int type, int group) {
    u8 idx;
    dBgScrollLimit_c *curr;
    switch (type) {
        case 0:
        case 3:
            idx = freeUpScrollLimit(*scrollLimit, group, areaNo);
            curr = &mScrLimit[areaNo][group][idx];
            curr->mL = scrollLimit->mL;
            curr->mR = scrollLimit->mR;
            curr->mU = scrollLimit->mU;
            curr->mD = scrollLimit->mD;
            curr->mL2 = scrollLimit->mL2;
            curr->mR2 = scrollLimit->mR2;
            curr->mU2 = scrollLimit->mU2;
            curr->mD2 = scrollLimit->mD2;
            curr->mL3 = scrollLimit->mL3;
            curr->mR3 = scrollLimit->mR3;
            curr->mU3 = scrollLimit->mU3;
            curr->mD3 = scrollLimit->mD3;
            curr->mL4 = scrollLimit->mL4;
            curr->mR4 = scrollLimit->mR4;
            curr->mU4 = scrollLimit->mU4;
            curr->mD4 = scrollLimit->mD4;
            curr->mFlags = scrollLimit->mFlags | 3;
            break;
        case 1:
            for (idx = 0; idx < 16; idx++) {
                dBgScrollLimit_c *curr = &mScrLimit[areaNo][group][idx];
                if ((curr->mFlags & 2) == 0 && curr->mR2 == scrollLimit->mR2) {
                    break;
                }
            }
            if (idx >= 16) {
                idx = freeUpScrollLimit(*scrollLimit, group, areaNo);
            }
            curr = &mScrLimit[areaNo][group][idx];
            curr->mL = scrollLimit->mL;
            curr->mU = scrollLimit->mU;
            curr->mD = scrollLimit->mD;
            curr->mL2 = scrollLimit->mL2;
            curr->mR2 = scrollLimit->mR2;
            curr->mL4 = scrollLimit->mL4;
            curr->mR4 = scrollLimit->mR4;
            curr->mU4 = scrollLimit->mU4;
            curr->mD4 = scrollLimit->mD4;
            curr->mFlags = curr->mFlags | scrollLimit->mFlags | 2;
            break;
        case 2:
            for (idx = 0; idx < 16; idx++) {
                dBgScrollLimit_c *curr = &mScrLimit[areaNo][group][idx];
                if ((curr->mFlags & 1) == 0 && curr->mR2 == scrollLimit->mR2) {
                    break;
                }
            }
            if (idx >= 16) {
                idx = freeUpScrollLimit(*scrollLimit, group, areaNo);
            }
            curr = &mScrLimit[areaNo][group][idx];
            curr->mR = (short) (scrollLimit->mR + 16.0f);
            curr->mU = scrollLimit->mU;
            curr->mD = scrollLimit->mD;
            curr->mL2 = scrollLimit->mL2;
            curr->mR2 = scrollLimit->mR2;
            curr->mL4 = scrollLimit->mL4;
            curr->mR4 = scrollLimit->mR4;
            curr->mU4 = scrollLimit->mU4;
            curr->mD4 = scrollLimit->mD4;
            curr->mFlags = curr->mFlags | scrollLimit->mFlags | 1;
            break;
        case 4:
            for (idx = 0; idx < 16; idx++) {
                dBgScrollLimit_c *curr = &mScrLimit[areaNo][group][idx];
                if ((curr->mFlags & 2) == 0 && curr->mD3 == scrollLimit->mD3) {
                    break;
                }
            }
            if (idx >= 16) {
                idx = freeUpScrollLimit2(*scrollLimit, group, areaNo);
            }
            curr = &mScrLimit[areaNo][group][idx];
            curr->mU2 = scrollLimit->mU2;
            curr->mL3 = scrollLimit->mL3;
            curr->mR3 = scrollLimit->mR3;
            curr->mU3 = scrollLimit->mU3;
            curr->mD3 = scrollLimit->mD3;
            curr->mL4 = scrollLimit->mL4;
            curr->mR4 = scrollLimit->mR4;
            curr->mU4 = scrollLimit->mU4;
            curr->mD4 = scrollLimit->mD4;
            curr->mFlags = curr->mFlags | scrollLimit->mFlags | 2;
            break;
        case 5:
            for (idx = 0; idx < 16; idx++) {
                dBgScrollLimit_c *curr = &mScrLimit[areaNo][group][idx];
                if ((curr->mFlags & 1) == 0 && curr->mD3 == scrollLimit->mD3) {
                    break;
                }
            }
            if (idx >= 16) {
                idx = freeUpScrollLimit2(*scrollLimit, group, areaNo);
            }
            curr = &mScrLimit[areaNo][group][idx];
            curr->mD2 = (short) (scrollLimit->mD2 + 16.0f);
            curr->mL3 = scrollLimit->mL3;
            curr->mR3 = scrollLimit->mR3;
            curr->mU3 = scrollLimit->mU3;
            curr->mD3 = scrollLimit->mD3;
            curr->mL4 = scrollLimit->mL4;
            curr->mR4 = scrollLimit->mR4;
            curr->mU4 = scrollLimit->mU4;
            curr->mD4 = scrollLimit->mD4;
            curr->mFlags = curr->mFlags | scrollLimit->mFlags | 1;
            break;
    }
}

void dBg_c::fn_8007E060(dBgSubstruct2_c *s, int idx) {
    for (u8 i = 0; i < 20; i++) {
        dBgSubstruct2_c *curr = getData2(idx, i);
        if (curr->mU8_1 >= 99) {
            curr->mFloat1 = s->mFloat1;
            curr->mFloat2 = s->mFloat2;
            curr->mFloat3 = s->mFloat3;
            curr->mFloat4 = s->mFloat4;
            curr->mU8_1 = s->mU8_1;
            curr->mU8_2 = s->mU8_2;
            curr->mU8_3 = s->mU8_3;
            return;
        }
    }
}

float dBg_c::getAreaUpLimitScroll() {
    dBgParameter_c *bgParam = dBgParameter_c::getInstance();
    float sizeY = bgParam->mSize.y;
    float posY = bgParam->mPos.y;
    float m = m_bg_p->getZoomTargetMin() * mVideo::getLayoutHeight() + (posY - sizeY);
    return mMoreFloats3[2] + m;
}
