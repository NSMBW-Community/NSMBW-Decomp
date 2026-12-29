#include <game/bases/d_a_ice.hpp>
#include <game/bases/d_a_player_manager.hpp>
#include <game/bases/d_actor_manager.hpp>
#include <game/bases/d_bg_parameter.hpp>
#include <game/bases/d_enemy.hpp>
#include <game/bases/d_enemy_manager.hpp>
#include <game/bases/d_game_com.hpp>
#include <game/bases/d_multi_manager.hpp>
#include <game/bases/d_quake.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/bases/d_score_manager.hpp>
#include <game/bases/d_res_mng.hpp>
#include <constants/sound_list.h>

ACTOR_PROFILE(ICE_ACTOR, daIce_c, BIT_FLAG(11));

mVec3_c l_mdl_defsize[daIce_c::ICE_TYPE_COUNT] = {
    dIceParam_c::smc_ICE_DEFSIZE_SQUARE,
    dIceParam_c::smc_ICE_DEFSIZE_TATE,
    dIceParam_c::smc_ICE_DEFSIZE_YOKO,
    dIceParam_c::smc_ICE_DEFSIZE_BIG_SQUARE,
    dIceParam_c::smc_ICE_DEFSIZE_BIG_TATE,
    dIceParam_c::smc_ICE_DEFSIZE_BIG_YOKO
};

const float l_float_speed[daIce_c::ICE_WEIGHT_COUNT] = { 0.8f, 0.8f, 0.8f, 0.8f };
const float l_toge_float_speed[daIce_c::ICE_WEIGHT_COUNT] = { 0.5f, 0.5f, 0.5f, 0.5f };
const float l_attach_float_speed[daIce_c::ICE_WEIGHT_COUNT] = { 0.3f, 0.35f, 0.425f, 0.8f };

const sCcDatNewF l_ice_cc = {
    {
        { 0.0f, 0.0f },
        { 4.0f, 4.0f }
    },
    CC_KIND_ENEMY,
    CC_ATTACK_NONE,
    BIT_FLAG(CC_KIND_PLAYER) | BIT_FLAG(CC_KIND_PLAYER_ATTACK) | BIT_FLAG(CC_KIND_YOSHI) |
        BIT_FLAG(CC_KIND_ENEMY) | BIT_FLAG(CC_KIND_ITEM) | BIT_FLAG(CC_KIND_TAMA) | BIT_FLAG(CC_KIND_KILLER),
    BIT_FLAG(CC_ATTACK_ICE_BREAK) | BIT_FLAG(CC_ATTACK_YOSHI_FIRE) | BIT_FLAG(CC_ATTACK_YOSHI_BULLET),
    CC_STATUS_NONE,
    daIce_c::ccCallBack
};

STATE_DEFINE(daIce_c, Freeze);
STATE_DEFINE(daIce_c, Cover);
STATE_DEFINE(daIce_c, Hop);
STATE_DEFINE(daIce_c, Sink);
STATE_DEFINE(daIce_c, PushSink);
STATE_DEFINE(daIce_c, Float);
STATE_DEFINE(daIce_c, SmallFloat);
STATE_DEFINE(daIce_c, FloatWait);
STATE_DEFINE(daIce_c, TogeFloat);
STATE_DEFINE(daIce_c, ShakeFloat);
STATE_DEFINE(daIce_c, Air);
STATE_DEFINE(daIce_c, Fall);
STATE_DEFINE(daIce_c, Land);
STATE_DEFINE(daIce_c, Dive);
STATE_DEFINE(daIce_c, YoganDive);
STATE_DEFINE(daIce_c, Carry);
STATE_DEFINE(daIce_c, Throw);
STATE_DEFINE(daIce_c, Drop);
STATE_DEFINE(daIce_c, Melt_Normal);

int daIce_c::create() {
    createMdl();

    mScale.set(1.0f, 1.0f, 1.0f);
    mInitialPos = mPos;
    mInitType = (InitType_e) ACTOR_PARAM(InitType);
    if (!ACTOR_PARAM(Unbreakable)) {
        mFlags |= FLAG_BREAKABLE;
    }
    if (!ACTOR_PARAM(NoCarry)) {
        mFlags |= FLAG_CARRYABLE;
    }

    mSpeedMax.y = -6.0f;
    mAnm.setPlayMode(m3d::FORWARD_LOOP, 0);
    mMdl.setAnm(mAnm, 1.0f);

    dEn_c *parent = (dEn_c *) getConnectParent();
    mPosDiff = parent->mPos - mPos;
    mpIceMng = &parent->mIceMng;

    calcMdl();
    mCollEntryTimer = 2;
    mIsWater = FALSE;
    mPrevPosX = mPos.x;

    switch (mInitType) {
        case INIT_FREEZE:
        case INIT_WATER_STUCK:
            changeState(StateID_Freeze);
            break;
        case INIT_COVER:
            changeState(StateID_Cover);
            break;
        case INIT_AIR:
            changeState(StateID_Air);
            break;
        case INIT_FALL:
            changeState(StateID_Fall);
            break;
        case INIT_WATER:
        case INIT_WATER_TOGE:
            mIsWater = TRUE;
            switch (dBc_c::checkWater(mPos.x, mPos.y, mLayer, nullptr)) {
                case dBc_c::WATER_CHECK_YOGAN:
                case dBc_c::WATER_CHECK_POISON:
                    yoganEffect();
                    mSpeed.y = -12.0f;
                    changeState(StateID_YoganDive);
                    break;
                default:
                    changeState(StateID_Sink);
                    break;
            }
            break;
        case INIT_HOP:
            changeState(StateID_Hop);
            break;
        default:
            changeState(StateID_Land);
            break;
    }
    mPrevPos = mPos;
    return SUCCEEDED;
}

void daIce_c::createMdl() {
    int iceType = ACTOR_PARAM(IceType);
    mAllocator.createFrmHeap();

    mResFileMdl = dResMng_c::m_instance->getRes("ice", "g3d/ice.brres");
    const static char *cs_ice_mdl_name[daIce_c::ICE_TYPE_COUNT] = {
        "ice_A1", "ice_B1", "ice_C1",
        "ice_A2", "ice_B2", "ice_C2"
    };
    const char *iceMdlName = cs_ice_mdl_name[iceType];
    nw4r::g3d::ResMdl mdl = mResFileMdl.GetResMdl(iceMdlName);
    mMdl.create(mdl, &mAllocator, 0x24);
    setSoftLight_MapObj(mMdl);
    mMdl.setPriorityDraw(127, 128);

    const static char *cs_ice_anm_name[daIce_c::ICE_TYPE_COUNT] = {
        "ice_A1", "ice_B1", "ice_C1",
        "ice_A2", "ice_B2", "ice_C2"
    };
    const char *iceAnmName = cs_ice_anm_name[iceType];
    mResFileAnm = mResFileMdl.GetResAnmTexSrt(iceAnmName);
    mAnm.create(mdl, mResFileAnm, &mAllocator);
    mAnm.setAnm(mMdl, mResFileAnm, 0, m3d::FORWARD_LOOP);

    mAllocator.adjustFrmHeap();
}

int daIce_c::preExecute() {
    if (dActorState_c::preExecute() == NOT_READY) {
        return NOT_READY;
    }

    dEn_c *parent = (dEn_c *) getConnectParent();
    if (parent == nullptr) {
        deleteRequest();
        return NOT_READY;
    }

    if (mCollEntryTimer > 0) {
        if (--mCollEntryTimer == 0) {
            mCc.mCcData.mBase.mSize.set(mSize.x * 0.5f, mSize.y * 0.5f);
            mCc.mCcData.mVsDamage |= BIT_FLAG(CC_ATTACK_SPIN_LIFT_UP);
            mCc.mCcData.mAttack = CC_ATTACK_NONE;
            mBgCtr.entry();
        }
    }
    if (!mBreakRequested && isQuakeDamage() && dQuake_c::m_instance->mFlags & 6) {
        quakeDamage();
        return NOT_READY;
    }

    mPrevPosX = mPos.x;
    return SUCCEEDED;
}

int daIce_c::execute() {
    mStateMgr.executeState();
    mAnm.play();
    mIceEfMaker.execute();
    if (!isState(StateID_Melt_Normal)) {
        enlargeBgc();
        mBgCtr.calc();
        if (canCarry()) {
            mVec2_c triggerSize(mSize.x * 0.5f + 2.0f, mSize.y * 0.5f + 2.0f);
            carryFukidashiCheck(17, triggerSize);
        } else if (mCarryFukidashiPlayerNo >= 0) {
            carryFukidashiCancel(17, -1);
        }
    }
    mPrevPos = mPos;
    mBgCollFlags = COLL_NONE;
    return SUCCEEDED;
}

int daIce_c::draw() {
    mMdl.entry();
    return SUCCEEDED;
}

void daIce_c::deleteReady() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
       dAcPy_c *player = daPyMng_c::getPlayer(i);
        if (player != nullptr && fManager_c::searchBaseByID(player->mCarryActorID) == this) {
            player->cancelCarry(this);
        }
    }
    if (mCarryFukidashiPlayerNo >= 0) {
        carryFukidashiCancel(17, -1);
    }
}

int daIce_c::doDelete() {
    mIceEfMaker.fin();
    return SUCCEEDED;
}

void daIce_c::calcMdl() {
    mVec3_c pos = mModelPos;
    mAng3_c ang = mAngle;
    changePosAngle(&pos, &ang, 1);
    mMatrix.trans(pos.x, pos.y, pos.z);
    mMatrix.YrotM(ang.y);
    mMatrix.XrotM(ang.x);
    mMatrix.concat(mMtx_c::createTrans(0.0f, mSize.y * 0.5f, 0.0f));
    mMatrix.ZrotM(ang.z);
    mMatrix.concat(mMtx_c::createTrans(0.0f, mSize.y * -0.5f, 0.0f));
    mMdl.setLocalMtx(&mMatrix);
    mMdl.setScale(mScale);
    mMdl.calc(false);
}

bool daIce_c::useObjBgRevDirCheck(dBg_ctr_c *collider) {
    if (collider != nullptr && collider->mFlags & 0x800 && collider->mpActor->checkCarried(nullptr)) {
        mBgCollFlags = COLL_NONE;
        return false;
    }

    return true;
}

bool daIce_c::useRideRevDirCheck() {
    if (mBc.mpCtrFoot != nullptr) {
        return daIce_c::useObjBgRevDirCheck(mBc.mpCtrFoot);
    }
    return true;
}

void daIce_c::setInfo(mVec3_c size, dIceEfScale_c scale) {
    initSize(size);
    initPos();
    initWeight();
    initCollision();
    initEffect(scale);
    mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_FREEZE);
    mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_SMOKE);
}

void daIce_c::initSize(const mVec3_c &scale) {
    mScale = scale;

    mVec3_c blockSize;
    blockSize.x = l_mdl_defsize[ACTOR_PARAM(IceType)].x * scale.x;
    blockSize.y = l_mdl_defsize[ACTOR_PARAM(IceType)].y * scale.y;
    blockSize.z = l_mdl_defsize[ACTOR_PARAM(IceType)].z * scale.z;

    mSize = blockSize;
    mCenterOffs.set(0.0f, mSize.y * 0.5f, 0.0f);
}

void daIce_c::initPos() {
    if (isState(StateID_Land)) {
        float height = 0.0f;
        if (calcLandLine(height)) {
            mPos.y = height + 1.0f;
        }
        mLastPos.y = mPos.y + 8.0f;
    } else if (isState(StateID_Fall)) {
        float height = 0.0f;
        if (calcLandLine(height)) {
            mPos.y = height + 1.0f;
        }
        mLastPos.y = mPos.y + 8.0f;
    }
}

void daIce_c::initWeight() {
    float area = mSize.x * mSize.y;
    if (area < 600.0f) {
        mWeightType = ICE_WEIGHT_LIGHTEST;
    } else if (area < 1536.0f) {
        mWeightType = ICE_WEIGHT_LIGHT;
    } else if (area < 3072.0f) {
        mWeightType = ICE_WEIGHT_HEAVY;
    } else {
        mWeightType = ICE_WEIGHT_HEAVIEST;
    }
}

void daIce_c::initCollision() {
    dEn_c *parent = (dEn_c *) getConnectParent();
    mLayer = parent->mLayer;
    setBc();
    if (isState(StateID_Land)) {
        mBcPointWall.mFlags |= BIT_FLAG(30);
    }

    float sides[] = { 1.0f, -1.0f };
    if (isState(StateID_Land) || isState(StateID_Air) || isState(StateID_Fall)) {
        mBc.checkWall(&sides[0]);
        mBc.checkWall(&sides[1]);
    }

    mCc.set(this, (sCcDatNewF *) &l_ice_cc);
    mCc.mCcData.mBase.mOffset.set(0.0f, mSize.y * 0.5f);
    mCc.mCcData.mBase.mSize.set(mSize.x * 0.5f, mSize.y * 0.5f - 1.0f);
    mCc.mpFriendActor = parent;
    if (mCollEntryTimer > 0) {
        mCc.mCcData.mAttack = CC_ATTACK_SHELL;
    }

    float w = mSize.x * 0.5f;
    float h = mSize.y * 0.5f;
    mBgCtr.set(this, 0.0f, 0.0f, 0.0f, 0.0f, callBackFoot, callBackHead, callBackWall, 1, 0, nullptr);
    mBgCtr.mpCheckRevFoot = checkRevFoot;
    mBgCtr.mpCheckRevHead = checkRevHead;
    mBgCtr.mpCheckRevWall = checkRevWall;
    mCurrBgcSize.x = 0.0f;
    mCurrBgcSize.y = 0.0f;
    mBgcSizeIncrease.x = w / 8.0f;
    if (mIsWater == FALSE) {
        mBgcSizeIncrease.y = mSize.y / 8.0f;
    } else {
        mBgcSizeIncrease.y = h / 8.0f;
    }
    mBgCtr.mLayer = mLayer;
    mBgCtr.mFlags = 0;
    mBgCtr.mFlags2 = 1;
    mBgCtr.setAngleY3((s16 *) &smc_OBJBG_DUMMY_ANGLE);
    if (mFlags & FLAG_BREAKABLE) {
        mBgCtr.mFlags |= 0xd68;
    } else {
        mBgCtr.mFlags |= 0xc08;
    }
    u8 amiLine = 3;
    if (parent->mFlags & dEn_c::EN_FLAG_2) {
        amiLine = l_Ami_Line[parent->mAmiLayer];
    }
    mCc.mAmiLine = amiLine;
    mBc.mAmiLine = amiLine;
    mBgCtr.mAmiLine = amiLine;
}

void daIce_c::initEffect(dIceEfScale_c scale) {
    dIceEfScale_c *pScale = nullptr;
    if (scale != dIceEfScale_c::Zero) {
        pScale = &scale;
    }
    mIceEfMaker.init(ACTOR_PARAM(IceType), pScale);
}

bool daIce_c::checkInstantBreak(BOOL checkBg) {
    if (checkPlayerIn()) {
        return true;
    }

    if (checkBg && checkBgIn()) {
        return true;
    }

    return false;
}

bool daIce_c::checkPlayerIn() {
    float boundLeft = mPos.x - mSize.x * 0.5f;
    float boundRight = mPos.x + mSize.x * 0.5f;
    float boundTop = mPos.y + mSize.y;
    float boundBottom = mPos.y;

    dCc_c *playerColl;
    daPlBase_c *player;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        player = daPyMng_c::getCtrlPlayer(i);
        if (player != nullptr && daPyMng_c::checkPlayer(i)) {
            playerColl = &player->mCc;
            float plLeft = playerColl->getLeftPos();
            float plRight = playerColl->getRightPos();
            float plTop = playerColl->getLeftPos(); // [???]
            float plBottom = playerColl->getRightPos(); // [???]
            if (
                plLeft > boundRight ||
                plRight < boundLeft ||
                plBottom > boundTop ||
                plTop < boundBottom
            ) {
                continue;
            }
            return true;
        }
    }
    return false;
}

bool daIce_c::checkBgIn() {
    u8 layer = getLayer();
    u8 amiLine = getAmiLine();
    float yTop = mPos.y + mSize.y - 4.0f;
    float yBottom = mPos.y + 4.0f;
    for (; yTop > yBottom; yTop -= 16.0f) {
        float xLeft = mPos.x - (mSize.x * 0.5f - 4.0f);
        float xRight = mPos.x + (mSize.x * 0.5f - 4.0f);
        while (xLeft < xRight) {
            if (dBc_c::checkBg(xLeft, yTop, layer, amiLine, 0x819)) {
                return true;
            }
            xLeft += 16.0f;
        }
        if (dBc_c::checkBg(xRight, yTop, layer, amiLine, 0x819)) {
            return true;
        }
    }
    float xLeft = mPos.x - (mSize.x * 0.5f - 4.0f);
    float xRight = mPos.x + (mSize.x * 0.5f - 4.0f);
    for (; xLeft < xRight; xLeft += 16.0f) {
        if (dBc_c::checkBg(xLeft, yBottom, layer, amiLine, 0x819)) {
            return true;
        }
    }
    return dBc_c::checkBg(xRight, yBottom, layer, amiLine, 0x819);
}

bool daIce_c::calcLandLine(float &height) {
    float landLine[40];
    int linePointCount = 0;

    float xRight;
    float yBottom;
    float xLeft;

    xLeft = mPos.x - (mSize.x * 0.5f - 4.0f);
    xRight = mPos.x + (mSize.x * 0.5f - 4.0f);
    yBottom = mPos.y + 10.0f;

    for (; xLeft < xRight; xLeft += 8.0f) {
        mVec3_c pos(xLeft, yBottom, mPos.z);
        float groundHeight = 0.0f;
        bool checkRes = dBc_c::checkGround(&pos, &groundHeight, mLayer, 1, -1);
        landLine[linePointCount] = -3e7f;
        if (checkRes) {
            landLine[linePointCount] = groundHeight;
        }
        linePointCount++;
    }

    // Check the rightmost point
    mVec3_c pos(xRight, yBottom, mPos.z);
    float groundHeight = 0.0f;
    bool checkRes = dBc_c::checkGround(&pos, &groundHeight, mLayer, 1, -1);
    landLine[linePointCount] = -3e7f;
    if (checkRes) {
        landLine[linePointCount] = groundHeight;
    }
    linePointCount++;

    float maxHeight = -3e7;
    for (int i = 0; i < linePointCount; i++) {
        if (landLine[i] > maxHeight && landLine[i] <= yBottom) {
            maxHeight = landLine[i];
        }
    }

    bool result = false;
    if (maxHeight > mPos.y - 1.0f) {
        height = maxHeight;
        result = true;
    }
    return result;
}

void daIce_c::finalUpdate() {
    if (mBreakRequested) {
        return;
    }

    mVec3_c pos = mPos;
    if (isState(StateID_Carry)) {
        pos = calcCarryPos();
        mPos = pos;
    } else if (isState(StateID_Land) && mPos.x != mPrevPos.x) {
        u8 dir = mPos.x - mPrevPos.x < 0.0f ? 1 : 0;
        float side[] = { 1.0f, -1.0f };
        if (mBc.checkWallEnm(&side[dir])) {
            pos = mPos;
            mPos.x = mPrevPos.x;
            mLastPos = mPos;
        }
    }
    mModelPos = pos;
    u8 mask =
        BIT_FLAG(dActor_c::STAGE_ACTOR_GENERIC) |
        BIT_FLAG(dActor_c::STAGE_ACTOR_PLAYER) |
        BIT_FLAG(dActor_c::STAGE_ACTOR_YOSHI) |
        BIT_FLAG(dActor_c::STAGE_ACTOR_ENEMY);
    if (!(mExecStop & mask) && mShake) {
        shake();
    }
    if (!isState(StateID_Cover) && !isState(StateID_Melt_Normal)) {
        enemyAttach();
    }
    calcMdl();
}

bool daIce_c::isQuakeDamage() {
    if (getManager()->mThawTimer < 3) {
        return false;
    }
    if (isState(StateID_Freeze)) {
        if (getConnectParent()->mProfName == fProf::EN_IBARAMUSHI) {
            return true;
        }
        mVec3_c pos(mPos.x, mPos.y - 1.0f, mPos.z);
        float groundHeight = 0.0f;
        if (dBc_c::checkGround(&pos, &groundHeight, mLayer, 1, -1)) {
            if (groundHeight > pos.y - 2.0f) {
                return true;
            }
        }
    }
    if (isState(StateID_Land) || isState(StateID_Hop)) {
        if (mBc.isFoot()) {
            return true;
        }
    }

    return false;
}

void daIce_c::quakeDamage() {
    dActor_c *parent = (dActor_c *) getConnectParent(); // [Unused]
    if (!ACTOR_PARAM(NoQuakeScore)) {
        dEnemyMng_c::m_instance->breakdownSE(dEnemyMng_c::m_instance->m_154, mPos);
        dEnemyMng_c::m_instance->incQuakeComboCount(0);
        int comboCount = dEnemyMng_c::m_instance->m_154;
        if (comboCount >= 0) {
            if (comboCount >= 8) {
                dMultiMng_c::mspInstance->setClapSE();
            }
            dScoreMng_c::getInstance()->UnKnownScoreSet(this, comboCount, 0.0f, 24.0f);
        }
    }
    breakReq(dGameCom::rndInt(2), -1);
}

void daIce_c::combobreakReq(int dir, dActor_c *initiator) {
    dEn_c *parent = (dEn_c *) getConnectParent();
    int comboCount = -1;
    int plrNo = initiator->getPlrNo();
    if (plrNo >= 0 && plrNo < PLAYER_COUNT) {
        initiator->mComboMultiplier++;
        if (initiator->mComboMultiplier >= 8) {
            initiator->mComboMultiplier = 8;
        }
        comboCount = initiator->mComboMultiplier;
    }
    if (comboCount >= 0) {
        int comboScore = parent->mCombo.getComboScore(comboCount);
        if (comboScore >= 8) {
            dMultiMng_c::mspInstance->setClapSE();
        }
        dScoreMng_c::getInstance()->ScoreSet(this, comboScore, plrNo);
    }
    breakReq(dir, -1);
    parent->mPlayerNo = plrNo;
}

void daIce_c::plcombobreakReq(int dir, dActor_c *initiator) {
    dEn_c *parent = (dEn_c *) getConnectParent();
    int comboCount = -1;
    int plrNo = initiator->getPlrNo();
    if (plrNo >= 0 && plrNo < PLAYER_COUNT) {
        comboCount = dEnCombo_c::calcPlComboCnt(initiator);
    }
    if (comboCount >= 0) {
        int comboScore = parent->mCombo.getComboScore(comboCount);
        if (comboScore >= 8) {
            dMultiMng_c::mspInstance->setClapSE();
        }
        dScoreMng_c::getInstance()->ScoreSet(this, comboScore, plrNo);
    }
    breakReq(dir, -1);
    parent->mPlayerNo = plrNo;
}

void daIce_c::treadcombobreakReq(int dir, dActor_c *initiator) {
    dEn_c *parent = (dEn_c *) getConnectParent();

    int comboScore = parent->mCombo.getFumiScore(initiator);
    if (comboScore >= 8) {
        dMultiMng_c::mspInstance->setClapSE();
    }

    dScoreMng_c::getInstance()->ScoreSet(this, comboScore, initiator->getPlrNo());
    breakReq(dir, -1);
    parent->mPlayerNo = initiator->getPlrNo();
}

void daIce_c::starbreakReq(int dir, dActor_c *initiator) {
    dEn_c *parent = (dEn_c *) getConnectParent();

    int comboScore = parent->mCombo.getStarScore(initiator);
    if (comboScore >= 8) {
        dMultiMng_c::mspInstance->setClapSE();
    }

    dScoreMng_c::getInstance()->ScoreSet(this, comboScore, initiator->getPlrNo());
    breakReq(dir, -1);
    parent->mPlayerNo = initiator->getPlrNo();
}

void daIce_c::setBc() {
    if (ACTOR_PARAM(CollisionMode) == COLLISION_NONE) {
        mBc.set(this, nullptr, nullptr, nullptr);
        mBc.mpRc = nullptr;
        return;
    }

    mBcPointFoot.mFlags = SENSOR_IS_MANY;
    mBcPointFoot.mInfMargin = -(int) ((mSize.x * 0.5f - 3.0f) * 0x1000);
    mBcPointFoot.mSupMargin = ((mSize.x * 0.5f - 3.0f) * 0x1000);
    mBcPointFoot.mOffset = 0;

    mBcPointHead.mFlags = SENSOR_IS_MANY;
    mBcPointHead.mInfMargin = -(int) ((mSize.x * 0.5f - 3.0f) * 0x1000);
    mBcPointHead.mSupMargin = ((mSize.x * 0.5f - 3.0f) * 0x1000);
    mBcPointHead.mOffset = mSize.y * 0x1000;

    mBcPointWall.mFlags = SENSOR_IS_MANY;
    mBcPointWall.mInfMargin = 0x4000;
    mBcPointWall.mSupMargin = (mSize.y - 4.0f) * 0x1000;
    mBcPointWall.mOffset = (mSize.x * 0.5f - 0.5f) * 0x1000;

    mBc.set(this, mBcPointFoot, mBcPointHead, mBcPointWall);
}

void daIce_c::setCarryBc() {
    if (ACTOR_PARAM(CollisionMode) == COLLISION_NONE) {
        mBc.set(this, nullptr, nullptr, nullptr);
        mBc.mpRc = nullptr;
        return;
    }

    daPyMng_c::getPlayer(mPlayerNo); // [Unused return value]

    mBcPointFoot.mFlags = SENSOR_IS_MANY;
    mBcPointFoot.mInfMargin = -(int) ((mSize.x * 0.5f - 8.0f) * 0x1000);
    mBcPointFoot.mSupMargin = ((mSize.x * 0.5f - 8.0f) * 0x1000);
    mBcPointFoot.mOffset = 0;

    mBcPointHead.mFlags = SENSOR_IS_MANY;
    mBcPointHead.mInfMargin = -0x2000;
    mBcPointHead.mSupMargin = 0x2000;
    mBcPointHead.mOffset = (mSize.y + 1.0f) * 0x1000;

    mBcPointWall.mFlags = SENSOR_IS_MANY;
    mBcPointWall.mInfMargin = 0x6000;
    mBcPointWall.mSupMargin = (mSize.y - 6.0f) * 0x1000;
    if (mSize.x < 26.0f) {
        mBcPointWall.mOffset = 0x2000;
    } else {
        mBcPointWall.mOffset = mSize.x * 0.5f * 0x1000;
    }

    mBc.set(this, mBcPointFoot, mBcPointHead, mBcPointWall);
}

void daIce_c::enlargeBgc() {
    const static EnlargeFunc cs_enlarge_f[] = {
       &daIce_c::enlargeBgcLand, &daIce_c::enlargeBgcWater
    };

    (this->*cs_enlarge_f[mIsWater])();
}

void daIce_c::enlargeBgcLand() {
    float width = mSize.x * 0.5f;
    mCurrBgcSize.x += mBgcSizeIncrease.x;
    if (mCurrBgcSize.x >= width - 1.0f) {
        mCurrBgcSize.x = width - 1.0f;
    }

    mCurrBgcSize.y += mBgcSizeIncrease.y;
    if (mCurrBgcSize.y >= mSize.y - 1.0f) {
        mCurrBgcSize.y = mSize.y - 1.0f;
    }

    mBgCtr.setOfsX1(-mCurrBgcSize.x);
    mBgCtr.setOfsY1(mCurrBgcSize.y);
    mBgCtr.setOfsX2(mCurrBgcSize.x);
    mBgCtr.setOfsY2(0.0f);
}

void daIce_c::enlargeBgcWater() {
    float width = mSize.x * 0.5f;
    mCurrBgcSize.x += mBgcSizeIncrease.x;
    if (mCurrBgcSize.x >= width - 1.0f) {
        mCurrBgcSize.x = width - 1.0f;
    }

    float height = mSize.y * 0.5f;
    mCurrBgcSize.y += mBgcSizeIncrease.y;
    if (mCurrBgcSize.y >= height - 1.0f) {
        mCurrBgcSize.y = height - 1.0f;
    }

    mBgCtr.setOfsX1(-mCurrBgcSize.x);
    mBgCtr.setOfsY1(height + mCurrBgcSize.y);
    mBgCtr.setOfsX2(mCurrBgcSize.x);
    mBgCtr.setOfsY2(height - mCurrBgcSize.y);
}

void daIce_c::enemyAttach() {
    dActor_c *parent = (dActor_c *) getConnectParent();
    parent->mPos = mModelPos + mPosDiff;
}

void daIce_c::shake() {
    if (mInitType == INIT_WATER_TOGE) {
        watertogeShake();
    } else {
        normalShake();
    }
}

void daIce_c::normalShake() {
    // 2 frames left, 2 frames right
    float shakeDir = (dScStage_c::m_exeFrame & 2) ? 1.0f : -1.0f;
    mModelPos.x += shakeDir;
}

void daIce_c::watertogeShake() {
    mShakeRotSpeed += 0x180;
    if (mShakeRotSpeed > 0x5000) {
        mShakeRotSpeed = 0x5000;
    }
    mShakeRotAngle += mShakeRotSpeed;
    float sin = mAng(mShakeRotAngle).sin();
    mModelPos.x += sin;
    mAngle.z = mShakeRotAmplitude * sin;
}

void daIce_c::calcFloatAngle() {
    const static short cs_angle_dir[] = { -0x200, 0x200 };

    dEn_c *parent = (dEn_c *) getConnectParent();
    mFloatAngle += cs_angle_dir[parent->mBoyoMng.mDirection & 1];
    mAngle.z = mAng(mFloatAngle).sin() * 0x300;
}

void daIce_c::calcFloatSpeed() {
    if (mSpeedF > mFloatTargetSpeed) {
        mSpeedF -= mFloatAccel;
        if (mSpeedF <= mFloatTargetSpeed) {
            mSpeedF = mFloatTargetSpeed;
        }
    } else if (mSpeedF < mFloatTargetSpeed) {
        mSpeedF += mFloatAccel;
        if (mSpeedF >= mFloatTargetSpeed) {
            mSpeedF = mFloatTargetSpeed;
        }
    }
    mSpeed.x = -(mSpeedF * 4.0f) * mAngle.z.sin();
    mSpeed.y = mSpeedF * mAngle.z.cos();
    mSpeed.z = 0.0f;
    sLib::chase(&mExtraFloatSpeedX, 0.0f, 0.05f);
    mSpeed.x += mExtraFloatSpeedX;
}

bool daIce_c::checkPushSink(dActor_c *actor) {
    bool result = false;

    if (actor->mKind == STAGE_ACTOR_PLAYER) {
        dAcPy_c *player = (dAcPy_c *) actor;
        if (player->isMameAction()) {
            if (player->isStatus(daPlBase_c::STATUS_HIP_ATTACK_FALL)) {
                mPushSinkType = PUSH_SINK_HIP_ATTACK;
                result = true;
            }
        } else {
            if (
                player->isStatus(daPlBase_c::STATUS_HIP_ATTACK_FALL) ||
                player->isStatus(daPlBase_c::STATUS_SPIN_HIP_ATTACK_FALL)
            ) {
                mPushSinkType = PUSH_SINK_HIP_ATTACK;
                result = true;
            } else if (player->mSpeed.y < -3.0f) {
                mPushSinkType = PUSH_SINK_LAND;
                result = true;
            }
        }
    } else if (actor->mKind == STAGE_ACTOR_YOSHI) {
        daYoshi_c *yoshi = (daYoshi_c *) actor;
        if (yoshi->isStatus(daPlBase_c::STATUS_HIP_ATTACK_FALL)) {
            mPushSinkType = PUSH_SINK_HIP_ATTACK;
            result = true;
        } else if (yoshi->mSpeed.y < -3.0f) {
            mPushSinkType = PUSH_SINK_LAND;
            result = true;
        }
    }

    return result;
}

dIceMng_c *daIce_c::getManager() {
    return mpIceMng;
}

bool daIce_c::checkUnderBreak(dActor_c *actor) {
    if (isState(StateID_Fall) || isState(StateID_Air)) {
        if (!(actor->mKind != STAGE_ACTOR_PLAYER && actor->mKind != STAGE_ACTOR_YOSHI)) {
            daPlBase_c *pl = (daPlBase_c *) actor;

            int plrNo = actor->getPlrNo();
            if (plrNo >= 0 && plrNo < PLAYER_COUNT) {
                dQuake_c::getInstance()->startShock(actor->getPlrNo(), dQuake_c::TYPE_6, 2, 0, false);
            }

            pl->setDamage(this, daPlBase_c::DAMAGE_HEAD_BONK);
            return true;
        }
    }
    return false;
}

bool daIce_c::checkUpperBreak(dActor_c *actor) {
    return false;
}

bool daIce_c::checkSideBreak(dActor_c *actor, int direction) {
    if (isState(StateID_Throw)) {
        if (!(actor->mKind != STAGE_ACTOR_PLAYER && actor->mKind != STAGE_ACTOR_YOSHI)) {
            daPlBase_c *pl = (daPlBase_c *) actor;
            pl->setDamage(this, daPlBase_c::DAMAGE_HIP_ATTACK);
            return true;
        }
    }

    return false;
}

void daIce_c::breakEffect() {
    if (dBc_c::checkWater(mPos.x, mPos.y + mSize.y * 0.7f, mLayer, nullptr) == dBc_c::WATER_CHECK_WATER) {
        mIceEfMaker.m_00 &= ~BIT_FLAG(1);
        mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_WATER_BREAK);
    } else {
        mIceEfMaker.m_00 &= ~BIT_FLAG(1);
        mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_BREAK);
        mIceEfMaker.hahenEffect();
    }
}

void daIce_c::meltEffect() {
    if (dBc_c::checkWater(mPos.x, mPos.y + mSize.y * 0.7f, mLayer, nullptr) == dBc_c::WATER_CHECK_WATER) {
        mIceEfMaker.m_00 &= ~BIT_FLAG(1);
        mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_WATER_BREAK);
    } else {
        mIceEfMaker.m_00 &= ~BIT_FLAG(1);
        mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_RELEASE);
        mIceEfMaker.hahenEffect();
    }
}

void daIce_c::callBackHead(dActor_c *self, dActor_c *other) {
    daIce_c *ice = (daIce_c *) self;
    if (ice->isDestroy()) {
        return;
    }

    if (ice->mBgCtr.m_d8 & 0xe || ice->checkUnderBreak(other)) {
        daPlBase_c *pl = (daPlBase_c *) other;
        int dir = !(ice->mPos.x >= other->mPos.x);
        if (!(other->mKind != STAGE_ACTOR_PLAYER && other->mKind != STAGE_ACTOR_YOSHI) && pl->isStar()) {
            ice->starbreakReq(dir, other);
        } else {
            if (other->getPlrNo() == -1) {
                ice->breakReq(dir, ice->getPlrNo());
            } else {
                ice->breakReq(dir, other->getPlrNo());
            }
        }
    }
}

void daIce_c::callBackFoot(dActor_c *self, dActor_c *other) {
    daIce_c *ice = (daIce_c *) self;
    if (ice->isDestroy()) {
        return;
    }

    if (!(ice->mFlags & FLAG_BREAKABLE)) {
        if (
            ice->isState(StateID_Float) ||
            ice->isState(StateID_FloatWait) ||
            ice->isState(StateID_SmallFloat) ||
            ice->isState(StateID_PushSink)
        ) {
            if (ice->checkPushSink(other)) {
                ice->changeState(StateID_PushSink);
            }
        }
    } else if (ice->mBgCtr.m_d8 & 0xe || ice->checkUpperBreak(other)) {
        daPlBase_c *pl = (daPlBase_c *) other;
        int dir = !(ice->mPos.x >= other->mPos.x);
        if (!(other->mKind != STAGE_ACTOR_PLAYER && other->mKind != STAGE_ACTOR_YOSHI)) {
            ice->treadcombobreakReq(dir, other);
        } else {
            if (other->getPlrNo() == -1) {
                ice->breakReq(dir, ice->getPlrNo());
            } else {
                ice->breakReq(dir, other->getPlrNo());
            }
        }
    }
}

void daIce_c::callBackWall(dActor_c *self, dActor_c *other, u8 dir) {
    daPlBase_c *pl = (daPlBase_c *) other;
    daIce_c *ice = (daIce_c *) self;
    if (ice->isDestroy()) {
        return;
    }

    int breakDir = !(ice->mPos.x >= other->mPos.x);
    switch (other->mKind) {
        case STAGE_ACTOR_PLAYER:
            if (ice->mBgCtr.m_d8 & 0xe || ice->checkSideBreak(pl, dir)) {
                if (pl->isStar()) {
                    ice->starbreakReq(breakDir, pl);
                } else if (pl->isStatus(daPlBase_c::STATUS_PENGUIN_SLIDE)) {
                    ice->plcombobreakReq(breakDir, pl);
                } else {
                    ice->breakReq(breakDir, ice->getPlrNo());
                }
            }
            break;
        case STAGE_ACTOR_YOSHI:
            if (ice->mBgCtr.m_d8 & 0xe || ice->checkSideBreak(pl, dir)) {
                if (pl->isStar()) {
                    ice->starbreakReq(breakDir, pl);
                } else {
                    ice->breakReq(breakDir, ice->getPlrNo());
                }
            }
            break;
        default:
            if (ice->mBgCtr.m_d8 & 0xe || ice->checkSideBreak(pl, dir)) {
                if (pl->getPlrNo() == -1) {
                    ice->breakReq(breakDir, ice->getPlrNo());
                } else {
                    ice->combobreakReq(breakDir, pl);
                }
            }
            break;
    }
}

bool daIce_c::checkRevHead(dActor_c *self, dActor_c *other) {
    return self->mPosDelta.y < 0.0f;
}

bool daIce_c::checkRevFoot(dActor_c *self, dActor_c *other) {
    return self->mPosDelta.y > 0.0f;
}

bool daIce_c::checkRevWall(dActor_c *self, dActor_c *other, u8 dir) {
    if (dir == DIR_LR_L) {
        if (self->mPosDelta.x > 0.0f || self->m_1eb.x > 0.0f) {
            return true;
        }
    } else {
        if (self->mPosDelta.x < 0.0f || self->m_1eb.x < 0.0f) {
            return true;
        }
    }
    return false;
}

void daIce_c::ccCallBack(dCc_c *self, dCc_c *other) {
    daIce_c *ice = (daIce_c *) self->getOwner();
    dActor_c *actor = other->getOwner();

    int dir = !(ice->mPos.x <= actor->mPos.x);

    ProfileName otherProf = actor->mProfName;
    if (otherProf == fProf::ICE_ACTOR) {
        daIce_c *otherIce = (daIce_c *) actor;
        if (ice->getManager() == otherIce->getManager()) {
            return;
        }
    }

    if (otherProf == fProf::EN_TOGETEKKYU || otherProf == fProf::EN_BIG_TOGETEKKYU) {
        return;
    }

    if (ice->isDestroy()) {
        return;
    }

    if (other->mCcData.mAttack == CC_ATTACK_ICE_BREAK || other->mCcData.mStatus & CC_STATUS_9) {
        ice->breakReq(dir ^ 1, -1);
        self->mInfo |= CC_NO_HIT;
        return;
    }

    if (
        self->mCcData.mAttack == CC_ATTACK_SHELL &&
        (
            other->mCcData.mStatus & CC_STATUS_8 ||
            other->mCcData.mKind == CC_KIND_BALLOON
        )
    ) {
        ice->breakReq(dir ^ 1, ice->getPlrNo());
        self->mInfo |= CC_NO_HIT;
        return;
    }

    if (!(ice->mFlags & FLAG_BREAKABLE)) {
        return;
    }

    if (other->mCcData.mAttack == CC_ATTACK_YOSHI_BULLET || other->mCcData.mAttack == CC_ATTACK_YOSHI_FIRE) {
        ice->combobreakReq(dir ^ 1, actor);
        self->mInfo |= CC_NO_HIT;
        return;
    }

    if (other->mCcData.mAttack == CC_ATTACK_SHELL) {
        if (actor->checkCarried(nullptr)) {
            return;
        }

        bool isShell = actor->mKind == STAGE_ACTOR_ENEMY && ((dEn_c *) actor)->mFlags & dEn_c::EN_IS_SHELL;
        if (isShell) {
            return;
        }

        ice->combobreakReq(dir ^ 1, actor);
        self->mInfo |= CC_NO_HIT;
        return;
    }

    if (actor->mKind != STAGE_ACTOR_ENEMY && actor->mKind != STAGE_ACTOR_GENERIC) {
        return;
    }

    if (other->mCcData.mKind == CC_KIND_KILLER) {
        ice->breakReq(dir ^ 1, -1);
        self->mInfo |= CC_NO_HIT;
        return;
    }

    if (
        ice->isState(StateID_Carry) &&
        other->mCcData.mVsDamage & BIT_FLAG(CC_ATTACK_SHELL) &&
        actor->mProfName != fProf::EN_KANITAMA
    ) {
        ice->breakReq(dir ^ 1, ice->getPlrNo());
        self->mInfo |= CC_NO_HIT;
    }
}

void daIce_c::ccCallBack_Water(dCc_c *self, dCc_c *other) {
    daIce_c *ice = (daIce_c *) self->getOwner();
    dActor_c *actor = (dActor_c *) other->getOwner();

    int dir = !(ice->mPos.x <= actor->mPos.x);

    if (actor->mProfName == fProf::ICE_ACTOR) {
        daIce_c *otherIce = (daIce_c *) actor;
        if (ice->getManager() == otherIce->getManager()) {
            return;
        }
    }
    if (other->mCcData.mAttack == CC_ATTACK_ICE_BREAK) {
        ice->breakReq(dir ^ 1, -1);
        self->mInfo |= CC_NO_HIT;
    }
}

void daIce_c::block_hit_init() {
    breakReq(dGameCom::rndInt(2) & 1, mPlayerNo);
}

void daIce_c::breakReq(int dir, int playerNo) {
    dEn_c *parent = (dEn_c *) getConnectParent();

    parent->mIceDeathDirection = dir;
    parent->mPlayerNo = playerNo;

    getManager()->setDestroyMode(dIceMng_c::DESTROY_BREAK);

    if (playerNo >= 0 && playerNo < PLAYER_COUNT) {
        int damageScore = parent->mCombo.getDamageScore();
        dScoreMng_c::getInstance()->ScoreSet(this, damageScore, playerNo);
    }

    carryFukidashiCancel(17, -1);
    mBgCtr.release();
    parent->mPlayerNo = playerNo;
    mBreakRequested = TRUE;
}

void daIce_c::floatbreakReq() {
    dEn_c *parent = (dEn_c *) getConnectParent();

    parent->mPlayerNo = getManager()->mPlrNo;
    getManager()->setDestroyMode(dIceMng_c::DESTROY_VANISH);
    mBreakRequested = TRUE;
}

bool daIce_c::checkNetIn() {
    float width = mSize.x * 0.5f - 6.0f;
    if (dBc_c::checkWireNet(mPos.x - width, mPos.y + mSize.y - 6.0f, mLayer)) {
        return true;
    }
    if (dBc_c::checkWireNet(mPos.x + width, mPos.y + mSize.y - 6.0f, mLayer)) {
        return true;
    }
    if (dBc_c::checkWireNet(mPos.x - width, mPos.y + 6.0f, mLayer)) {
        return true;
    }
    if (dBc_c::checkWireNet(mPos.x + width, mPos.y + 6.0f, mLayer)) {
        return true;
    }
    return false;
}

void daIce_c::setCarry(dActor_c *actor) {
    mPlayerNo = actor->getPlrNo();
    mCarriedByPlrNo = mPlayerNo;
    mBgCtr.mpCarryActor = actor;
    carryFukidashiCancel(17, mCarriedByPlrNo);
    dGameCom::onFuKiDaShiFlag(mCarriedByPlrNo, 17);
    changeState(StateID_Carry);
}

bool daIce_c::checkPlHasami(int *plrNo) {
    int res = 0;

    if (checkPlAttach_Foot(&res, plrNo) && res != 0) {
        return true;
    } else if (checkPlAttach_Head(&res) && res != 0) {
        return true;
    } else if (checkPlAttach_Wall(DIR_LR_R, &res) && res == WALL_ATTACH_STUCK) {
        return true;
    } else if (checkPlAttach_Wall(DIR_LR_L, &res) && res == WALL_ATTACH_STUCK) {
        return true;
    }

    return false;
}

bool daIce_c::checkPlAttach_Head(BOOL *playerTouchingCeiling) {
    if (playerTouchingCeiling != nullptr) {
        *playerTouchingCeiling = FALSE;
    }

    bool result = false;
    for (dBc_c *curr = mBgCtr.mpTriggeredHead; curr != nullptr; curr = curr->mTriggeredHeadSensor) {
        if (
            curr->mpOwner != nullptr &&
            !(curr->mpOwner->mKind != STAGE_ACTOR_PLAYER && curr->mpOwner->mKind != STAGE_ACTOR_YOSHI)
        ) {
            daPlBase_c *pl = (daPlBase_c *) curr->mpOwner;
            if (playerTouchingCeiling != nullptr && pl->isNowBgCross(daPlBase_c::BGC_HEAD)) {
                *playerTouchingCeiling = TRUE;
            }
            result = true;
        }
    }
    return result;
}

bool daIce_c::checkPlAttach_Foot(BOOL *playerTouchingFloor, int *plrNo) {
    if (playerTouchingFloor != nullptr) {
        *playerTouchingFloor = FALSE;
    }
    if (plrNo != nullptr) {
        *plrNo = -1;
    }

    bool result = false;
    for (dBc_c *curr = mBgCtr.mpTriggeredFoot; curr != nullptr; curr = curr->mTriggeredFootSensor) {
        if (
            curr->mpOwner != nullptr &&
            !(curr->mpOwner->mKind != STAGE_ACTOR_PLAYER && curr->mpOwner->mKind != STAGE_ACTOR_YOSHI)
        ) {
            daPlBase_c *pl = (daPlBase_c *) curr->mpOwner;
            if (playerTouchingFloor != nullptr && pl->isNowBgCross(daPlBase_c::BGC_FOOT)) {
                *playerTouchingFloor = TRUE;
            }
            if (plrNo != nullptr) {
                *plrNo = pl->getPlrNo();
            }
            result = true;
        }
    }
    return result;
}

bool daIce_c::checkPlAttach_Wall(int dir, int *checkResult) {
    if (checkResult != nullptr) {
        *checkResult = WALL_ATTACH_NONE;
    }

    bool result = false;
    for (dBc_c *curr = mBgCtr.mpTriggeredWall; curr != nullptr; curr = curr->getLinkW(&mBgCtr)) {
        if (
            curr->mpOwner != nullptr &&
            !(curr->mpOwner->mKind != STAGE_ACTOR_PLAYER && curr->mpOwner->mKind != STAGE_ACTOR_YOSHI)
        ) {
            daPlBase_c *pl = (daPlBase_c *) curr->mpOwner;
            if (dir == DIR_LR_R) {
                if (pl->mPos.x >= mPos.x) {
                    if (
                        checkResult != nullptr &&
                        (
                            pl->isNowBgCross(daPlBase_c::BGC_WALL_TOUCH_R_2) ||
                            pl->isNowBgCross(daPlBase_c::BGC_SIDE_LIMIT_R)
                        )
                    ) {
                        *checkResult = WALL_ATTACH_TOUCH;
                        if (checkPlHasami_Wall(pl, dir)) {
                            *checkResult = WALL_ATTACH_STUCK;
                        }
                    }
                    result = true;
                }
            } else {
                if (pl->mPos.x <= mPos.x) {
                    if (
                        checkResult != nullptr &&
                        (
                            pl->isNowBgCross(daPlBase_c::BGC_WALL_TOUCH_L_2) ||
                            pl->isNowBgCross(daPlBase_c::BGC_SIDE_LIMIT_L)
                        )
                    ) {
                        *checkResult = WALL_ATTACH_TOUCH;
                        if (checkPlHasami_Wall(pl, dir)) {
                            *checkResult = WALL_ATTACH_STUCK;
                        }
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

bool daIce_c::checkPlHasami_Wall(dActor_c *actor, int dir) {
    const static float cs_check_dir_prm[] = { 1.0f, -1.0f };

    daPlBase_c *pl = (daPlBase_c *) actor;

    bool result = false;
    float margin = -2.0f;
    if (mPosDelta.x * cs_check_dir_prm[dir] > 0.0f) {
        margin = 0.0f;
        result = true;
    } else if (pl->m_d80[(u8) dir] * cs_check_dir_prm[dir] < 0.0f) {
        margin = -1.0f;
        result = true;
    }

    if (result && pl->checkInsideCrossBg(margin)) {
        return true;
    } else {
        return false;
    }
}

mVec3_c daIce_c::calcCarryPos() {
    float zero = 0.0f;
    dAcPy_c *player = daPyMng_c::getPlayer(mCarriedByPlrNo);

    if (player->isStatus(daPlBase_c::STATUS_OUT_OF_PLAY)) {
        return mPos;
    }

    mMtx_c carryMtx = mMtx_c::createTrans(player->getCarryPos());
    carryMtx.concat(player->getModel()->getMtx());
    carryMtx.concat(mMtx_c::createTrans(zero, zero, zero));
    mVec3_c carryPos;
    carryMtx.multVecZero(carryPos);
    return carryPos;
}

BOOL daIce_c::canCarry() const {
    if (!(mFlags & FLAG_CARRYABLE)) {
        return false;
    }

    if (mWeightType >= ICE_WEIGHT_HEAVY) {
        return false;
    }

    if (
        isState(StateID_Land) ||
        isState(StateID_Hop) ||
        isState(StateID_Freeze)
    ) {
        return true;
    }

    return false;
}

fBaseID_e daIce_c::getParentID() {
    fBase_c *parent = getConnectParent();
    if (parent == nullptr) {
        return BASE_ID_NULL;
    }
    return parent->mUniqueID;
}

void daIce_c::yoganEffect() {
    mVec3_c efPos(mPos.x, mPos.y, 6500.0f);

    bool cmn = false;
    if (
        dScStage_c::m_instance != nullptr &&
        dScStage_c::m_instance->mCurrWorld == WORLD_8 &&
        dScStage_c::m_instance->mCurrCourse == STAGE_3
    ) {
        cmn = true;
    }
    if (cmn) {
        mEf::createEffect("Wm_en_cmnmagmawave", 0, &efPos, nullptr, nullptr);
    } else {
        mEf::createEffect("Wm_en_magmawave", 0, &efPos, nullptr, nullptr);
    }

    mIceEfMaker.m_00 &= ~BIT_FLAG(1);
    mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_YOGAN);
    dAudio::g_pSndObjMap->startSound(SE_OBJ_CMN_SPLASH_LAVA, efPos, 0);
}

void daIce_c::poisonEffect() {
    mVec3_c efPos(mPos.x, mPos.y, 6500.0f);

    mIceEfMaker.m_00 &= ~BIT_FLAG(1);
    mIceEfMaker.createEffect(dIceEfMaker_c::ICE_EF_POISON);
    dAudio::g_pSndObjMap->startSound(SE_OBJ_CMN_SPLASH_POISON, efPos, 0);
}

void daIce_c::initializeState_Freeze() {
    mCc.entry();
}

void daIce_c::finalizeState_Freeze() {
    mModelPos = mInitialPos;
    enemyAttach();
}

void daIce_c::executeState_Freeze() {
    int plr = -1;
    if (checkPlHasami(&plr)) {
        breakReq(dGameCom::rndInt(2), plr);
    }
}

void daIce_c::initializeState_Hop() {
    dActor_c *parent = (dActor_c *) getConnectParent();

    mSpeed.x = parent->mSpeed.x;
    mSpeed.y = parent->mSpeed.y;
    mSpeed.z = 0.0f;
    mAccelY = -0.1875f;

    mTimer = 3;
    mFlags &= ~FLAG_CARRYABLE;

    mBcPointFoot.mFlags |= 0x44;
    mBcPointHead.mFlags |= 0x44;
    mBcPointWall.mFlags |= 0x44;

    mPos.z = 1000.0f;
    m_23b = 1;
}

void daIce_c::finalizeState_Hop() {
    mBcPointFoot.mFlags &= ~0x44;
    mBcPointHead.mFlags &= ~0x44;
    mBcPointWall.mFlags &= ~0x44;
}

void daIce_c::executeState_Hop() {
    calcSpeedY();
    posMove();
    int dir = !(mSpeed.x >= 0.0f);
    if (mSpeed.y <= 0.0f) {
        bool isFoot = mBc.isFoot();
        if (mBc.checkWall(nullptr)) {
            mSpeed.x = mSpeed.x * -0.5f;
        }
        if (mBc.checkFootEnm()) {
            if (!isFoot) {
                getManager()->set_2c(0);
                mSpeed.x = 0.0f;
                mCc.entry();
                mFlags |= FLAG_CARRYABLE;
                dAudio::g_pSndObjMap->startSound(SE_OBJ_PNGN_ICE_LAND, mPos, 0);
            }
            mSpeed.y = 0.0f;
        } else {
            if (checkPlAttach_Wall(dir, nullptr) || checkPlAttach_Foot(nullptr, nullptr)) {
                breakReq(dir ^ 1, getManager()->mPlrNo);
            }
        }
    }
}

void daIce_c::initializeState_Land() {
    mSpeed.set(0.0f, 0.0f, 0.0f);
    mBcPointWall.mFlags |= BIT_FLAG(30);
    mBcPointHead.mFlags |= BIT_FLAG(31);
    mBgCtr.mFlags |= BIT_FLAG(11);
}

void daIce_c::finalizeState_Land() {
    mBcPointWall.mFlags &= ~BIT_FLAG(30);
    mBcPointHead.mFlags &= ~BIT_FLAG(31);
}

void daIce_c::executeState_Land() {
    float height = 0.0f;
    dBc_c::WATER_TYPE_e waterRes = dBc_c::checkWater(mPos.x, mPos.y, mLayer, &height);
    if (waterRes == dBc_c::WATER_CHECK_WATER) {
        if (height >= mPos.y + mSize.y + 8.0f) {
            getManager()->set_2c(1);
            getManager()->setNonMeltTime();
            changeState(StateID_Float);
            return;
        }
    } else if (waterRes == dBc_c::WATER_CHECK_YOGAN) {
        if (height >= mPos.y + 4.0f) {
            getManager()->set_2c(1);
            getManager()->setNonMeltTime();
            mCc.release();
            yoganEffect();
            getManager()->set_14(1);
            mSpeed.y = -12.0f;
            changeState(StateID_YoganDive);
            return;
        }
    }

    if (!mCc.isLinked()) {
        mCc.entry();
    }

    calcSpeedY();
    posMove();
    dBc_c::Flag_e isFootEnm = mBc.checkFootEnm();
    if (isFootEnm) {
        mPos += mBc.mPushForce;
        mSpeed.y = 0.0f;
    }
    if (!(mBc.mFlags & dBc_c::FLAG_15)) {
        mBcPointHead.mFlags |= BIT_FLAG(31);
    }

    mBc.checkHead(isFootEnm);

    u8 dir = mPos.x - mBc.get_4c() < 0.0f;
    float dirs[] = { 1.0f, -1.0f };
    mBc.checkWallEnm(&dirs[dir]);
    mBc.checkWallEnm(&dirs[dir ^ 1]);

    if (mBc.mFlags & dBc_c::FLAG_15 && mBgCollFlags & COLL_FOOT) {
        if (!useRideRevDirCheck()) {
            mBgCollFlags &= ~COLL_FOOT;
        }
    }
    if (HasamareBgCheck()) {
        breakReq(dGameCom::rndInt(2), -1);
    } else {
        int plr = -1;
        if (checkPlHasami(&plr)) {
            breakReq(dGameCom::rndInt(2), plr);
        } else if (!isFootEnm) {
            mSpeed.y = 0.0f;
            changeState(StateID_Fall);
        }
    }
}

void daIce_c::initializeState_Cover() {}

void daIce_c::finalizeState_Cover() {}

void daIce_c::executeState_Cover() {
    dActor_c *parent = (dActor_c *) getConnectParent();
    mPos = parent->mPos - mPosDiff;

    int plr = -1;
    if (checkPlHasami(&plr)) {
        breakReq(dGameCom::rndInt(2), plr);
    }
}

void daIce_c::initializeState_Sink() {
    mSpeedF = -0.5f;
    mAccelF = 0.06f;
    mAngle.z = 0;
    mFloatTargetSpeed = 0.0f;
    mFloatAccel = std::fabs(mSpeedF) / 30.0f;
}

void daIce_c::finalizeState_Sink() {}

void daIce_c::executeState_Sink() {
    float prevWaterHeight = mWaterHeight;
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);

    if (mWaterHeight - prevWaterHeight < 0.0f) {
        if (mPos.y >= getFloatPosY()) {
            mPos.y = getFloatPosY();
            changeState(StateID_FloatWait);
            return;
        }
    }

    calcFloatSpeed();
    posMove();

    getConnectParent(); // [Unused return value]
    getManager(); // [Unused return value]

    if (std::fabs(mSpeed.y) < mFloatAccel) {
        if (mInitType == INIT_WATER_TOGE) {
            changeState(StateID_TogeFloat);
        } else {
            changeState(StateID_Float);
        }
    } else if (ACTOR_PARAM(CollisionMode) != COLLISION_NO_SINK_COLLISION) {
        float yPos = mPos.y;
        if (mBc.checkFoot()) {
            if (mBc.mFlags & dBc_c::FLAG_21) {
                mPos.y = yPos;
            } else {
                BOOL playerTouchingCeiling = FALSE;
                if (checkPlAttach_Head(&playerTouchingCeiling) && playerTouchingCeiling) {
                    floatbreakReq();
                }
            }
        }
    }
}

void daIce_c::initializeState_Float() {
    mFloatTargetSpeed = 0.7f;
    mFloatAccel = 0.0f;
    mSpeedF = 0.0f;
    mFloatAngle = 0;
    m_23b = 1;
}

void daIce_c::finalizeState_Float() {}

void daIce_c::executeState_Float() {
    calcFloatAngle();
    calcFloatSpeed();
    posMove();
    switch (m_23b) {
        default:
            break;
        case 1:
            mFloatAccel += 0.003f;
            if (mFloatAccel >= 0.025f) {
                mFloatAccel = 0.025f;
            }
            if (checkPlAttach_Head(nullptr)) {
                mFloatAccel = 0.05f;
                mFloatTargetSpeed = l_attach_float_speed[mWeightType];
                m_23b = 2;
            }
            break;
        case 2:
            BOOL playerTouchingCeiling = FALSE;
            if (!checkPlAttach_Head(&playerTouchingCeiling)) {
                mFloatAccel = 0.0f;
                mFloatTargetSpeed = l_float_speed[mWeightType];
                m_23b = 1;
            } else if (playerTouchingCeiling != FALSE) {
                mPushSinkType = PUSH_SINK_PRESS;
                changeState(StateID_PushSink);
                return;
            }
            break;
    }

    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);

    if (mPos.y >= getFloatPosY()) {
        changeState(StateID_FloatWait);
    } else {
        if (mBc.checkHead(0)) {
            floatbreakReq();
        }
    }
}

void daIce_c::initializeState_SmallFloat() {
    mFloatTargetSpeed = 0.5f;
    mFloatAccel = 0.0f;
    mSpeedF = 0.0f;
    mFloatAngle = 0;
    m_23b = 1;
}

void daIce_c::finalizeState_SmallFloat() {}

void daIce_c::executeState_SmallFloat() {
    calcFloatSpeed();
    posMove();
    switch (m_23b) {
        default:
            break;
        case 1:
            mFloatAccel += 0.002f;
            if (mFloatAccel >= 0.02f) {
                mFloatAccel = 0.02f;
            }
            if (checkPlAttach_Head(nullptr)) {
                mFloatAccel = 0.01f;
                mFloatTargetSpeed = l_attach_float_speed[mWeightType] * 0.75f;
                m_23b = 2;
            }
            break;
        case 2:
            BOOL playerTouchingCeiling = FALSE;
            if (!checkPlAttach_Head(&playerTouchingCeiling)) {
                mFloatAccel = 0.0f;
                mFloatTargetSpeed = 0.5f;
                m_23b = 1;
            } else if (playerTouchingCeiling != FALSE) {
                mPushSinkType = PUSH_SINK_PRESS;
                changeState(StateID_PushSink);
                return;
            }
            break;
    }

    float prevWaterHeight = mWaterHeight;
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);

    if (mPos.y >= getFloatPosY()) {
        changeState(StateID_FloatWait);
    } else {
        if (mWaterHeight > prevWaterHeight) {
            changeState(StateID_Float);
        } else if (mBc.checkHead(0)) {
            floatbreakReq();
        }
    }
}

void daIce_c::initializeState_FloatWait() {
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);
    mSpeed.x = 0.0f;
    mCurrFloatUpDown = 0;
    mFloatState = FLOAT_STATE_INIT;
    mBcPointHead.mFlags |= BIT_FLAG(7);
}

void daIce_c::finalizeState_FloatWait() {
    mBcPointHead.mFlags &= ~BIT_FLAG(7);
}

void daIce_c::executeState_FloatWait() {
    mAngle.z.chaseAngle(0, 0x10);

    float prevWaterHeight = mWaterHeight;
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);

    float waterHeightDiff = mWaterHeight - prevWaterHeight;
    if (waterHeightDiff > 0.0f) {
        mFloatState = FLOAT_STATE_RISING;
    } else if (waterHeightDiff < 0.0f) {
        mFloatState = FLOAT_STATE_LOWERING;
    } else {
        mFloatState = FLOAT_STATE_STILL;
    }

    float floatTarget = mWaterHeight - mSize.y * 0.5f;
    switch (mFloatState) {
        case FLOAT_STATE_RISING:
        case FLOAT_STATE_LOWERING:
            sLib::addCalc(&mPos.y, floatTarget, 0.1f, 1.0f, 0.05f);
            if (waterHeightDiff < 0.0f) {
                float maxPosY = mWaterHeight - mSize.y * 0.3f;
                if (mPos.y > maxPosY) {
                    mPos.y = maxPosY;
                }
            }
            break;
        case FLOAT_STATE_STILL:
            mCurrFloatUpDown += 0x280;
            mPos.y = floatTarget + nw4r::math::SinIdx(mCurrFloatUpDown) * 5.0f;
            break;
        default:
            break;
    }
    if (mBc.checkHead(0)) {
        floatbreakReq();
    } else {
        BOOL playerTouchingCeiling = FALSE;
        if (checkPlAttach_Head(&playerTouchingCeiling) && playerTouchingCeiling != FALSE) {
            mPushSinkType = PUSH_SINK_PRESS;
            changeState(StateID_PushSink);
        }
    }
}

void daIce_c::initializeState_PushSink() {
    const static float cs_float_speed[PUSH_SINK_COUNT] = {
        -0.85f, // PUSH_SINK_LAND
        -4.5f, // PUSH_SINK_HIP_ATTACK
        -1.0f // PUSH_SINK_PRESS
    };

    mSpeed.set(0.0f, cs_float_speed[mPushSinkType], 0.0f);
    mAngle.z = 0;
}

void daIce_c::finalizeState_PushSink() {}

void daIce_c::executeState_PushSink() {
    float prevWaterHeight = mWaterHeight;
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);
    if (mWaterHeight - prevWaterHeight < 0.0f && mPos.y >= getFloatPosY()) {
        mPos.y = getFloatPosY();
        changeState(StateID_FloatWait);
        mStateMgr.refreshState();
    } else {
        if (mSpeed.y < 0.0f) {
            float newVal;
            if (mPushSinkType == PUSH_SINK_PRESS) {
                newVal = sLib::addCalc(&mSpeed.y, 0.0f, 0.04f, 0.3f, 0.0f);
            } else {
                newVal = sLib::addCalc(&mSpeed.y, 0.0f, 0.07f, 0.5f, 0.0f);
            }
            if (newVal < 0.125f) {
                mSpeed.y = 0.0f;
            }
        }
        posMove();
        if (mSpeed.y >= 0.0f) {
            if (mPushSinkType == PUSH_SINK_LAND || mPushSinkType == PUSH_SINK_PRESS) {
                changeState(StateID_SmallFloat);
            } else {
                changeState(StateID_Float);
            }
        } else if (ACTOR_PARAM(CollisionMode) != COLLISION_NO_SINK_COLLISION) {
            float prevY = mPos.y;
            if (mBc.checkFoot()) {
                if (mBc.mFlags & dBc_c::FLAG_21) {
                    mPos.y = prevY;
                } else {
                    BOOL playerTouchingCeiling = FALSE;
                    if (checkPlAttach_Head(&playerTouchingCeiling) && playerTouchingCeiling != FALSE) {
                        floatbreakReq();
                    }
                }
            }
        }
    }
}

void daIce_c::initializeState_TogeFloat() {
    getManager()->set_2c(0);
    mFloatTargetSpeed = 0.4f;
    mFloatAccel = 0.0f;
    mFloatAngle = 0;
    m_23b = 1;
}

void daIce_c::finalizeState_TogeFloat() {}

void daIce_c::executeState_TogeFloat() {
    getManager(); // [Unused return value]

    calcFloatSpeed();
    posMove();
    switch (m_23b) {
        default:
            break;
        case 1:
            mFloatAccel += 0.003f;
            if (mFloatAccel >= 0.03f) {
                mFloatAccel = 0.03f;
            }
            if (checkPlAttach_Head(nullptr)) {
                mFloatAccel = 0.03f;
                mFloatTargetSpeed = 0.3f;
                m_23b = 2;
            }
            break;
        case 2: {
            BOOL playerTouchingCeiling = FALSE;
            if (!checkPlAttach_Head(&playerTouchingCeiling)) {
                mFloatAccel = 0.0f;
                mFloatTargetSpeed = l_toge_float_speed[mWeightType];
                m_23b = 1;
            } else if (playerTouchingCeiling != FALSE) {
                mSpeedF = -0.1f;
                mFloatAccel = 0.0f;
            }
            break;
        }
    }
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);
    if (mPos.y >= getFloatPosY()) {
        mPos.y = getFloatPosY();
    }
    if (mBc.checkHead(0)) {
        floatbreakReq();
    } else if (mShake) {
        changeState(StateID_ShakeFloat);
    }
}

void daIce_c::initializeState_ShakeFloat() {
    mShakeRotAmplitude = 0x300;
    mShakeRotSpeed = 0x600;
    mShakeRotAngle = 0;
    m_23b = 1;
}

void daIce_c::finalizeState_ShakeFloat() {}

void daIce_c::executeState_ShakeFloat() {
    calcFloatSpeed();
    posMove();
    switch (m_23b) {
        default:
            break;
        case 1:
            mFloatAccel += 0.005f;
            if (mFloatAccel >= 0.05f) {
                mFloatAccel = 0.05f;
            }
            if (checkPlAttach_Head(nullptr)) {
                mFloatAccel = 0.05f;
                mFloatTargetSpeed = l_attach_float_speed[mWeightType];
                m_23b = 2;
            }
            break;
        case 2:
            BOOL playerTouchingCeiling = FALSE;
            if (!checkPlAttach_Head(&playerTouchingCeiling)) {
                mFloatAccel = 0.0f;
                mFloatTargetSpeed = l_float_speed[mWeightType];
                m_23b = 1;
            } else if (playerTouchingCeiling != FALSE) {
                mSpeedF = -0.1f;
                mFloatAccel = 0.0f;
            }
            break;
    }
    dBc_c::checkWater(mPos.x, mPos.y, mLayer, &mWaterHeight);
    if (mPos.y >= getFloatPosY()) {
        mPos.y = getFloatPosY();
    }
    if (mBc.checkHead(0)) {
        floatbreakReq();
    }
}

void daIce_c::initializeState_Air() {
    mTimer = 120;
    mSpeed.set(0.0f, 0.0f, 0.0f);
    mCc.entry();
    mBcPointFoot.mFlags |= BIT_FLAG(31);
}

void daIce_c::finalizeState_Air() {
    mBcPointFoot.mFlags &= ~BIT_FLAG(31);
    mShake = false;
}

void daIce_c::executeState_Air() {
    mTimer--;
    if (mTimer == 0) {
        mSpeed.set(0.0f, 0.0f, 0.0f);
        changeState(StateID_Fall);
    } else if (mTimer == 40) {
        mShake = true;
    }
    int plr = -1;
    if (checkPlHasami(&plr)) {
        breakReq(dGameCom::rndInt(2), plr);
    } else {
        u8 dir = mPos.x - mBc.get_4c() < 0.0f;
        float dirs[] = { 1.0f, -1.0f };
        mBc.checkWallEnm(&dirs[dir]);
        mBc.checkWallEnm(&dirs[dir ^ 1]);
        float prevY = mPos.y;
        mBc.checkFoot();
        mPos.y = prevY;
    }
}

void daIce_c::initializeState_Fall() {
    getManager(); // [Unused return value]

    mStartFallY = mPos.y;
    if (getOldStateID() == StateID_Air) {
        mAccelY = -1.0f;
    } else {
        mAccelY = -0.1875f;
    }
}

void daIce_c::finalizeState_Fall() {
    mBcPointWall.mFlags &= ~BIT_FLAG(30);
    getManager()->set_2c(0);
}

void daIce_c::executeState_Fall() {
    mCc.entry();
    calcSpeedY();
    posMove();
    getManager(); // [Unused return value]

    u8 dir = mPos.x - mBc.get_4c() < 0.0f;
    float dirs[] = { 1.0f, -1.0f };
    mBc.checkWallEnm(&dirs[dir]);
    mBc.checkWallEnm(&dirs[dir ^ 1]);
    if (mBc.checkFootEnm()) {
        float fallHeight = std::fabs(mPos.y - mStartFallY);
        dEn_c *parent = (dEn_c *) getConnectParent();
        if (parent->mFlags & BIT_FLAG(17) || fallHeight >= 24.0f) {
            int dir = dGameCom::rndInt(2);
            dActorMng_c::m_instance->createUpCoin(getCenterPos(), dir, 1, 0);
            breakReq(dir ^ 1, -1);
        } else {
            if (fallHeight >= 12.0f) {
                dAudio::g_pSndObjMap->startSound(SE_OBJ_PNGN_ICE_LAND, mPos, 0);
            }
            mSpeed.y = 0.0f;
            changeState(StateID_Land);
        }
    } else {
        float height = 0;
        dBc_c::WATER_TYPE_e waterRes = dBc_c::checkWater(mPos.x, mPos.y + mSize.y * 0.2f, mLayer, &height);
        if (waterRes == dBc_c::WATER_CHECK_WATER) {
            mSpeed.x = 0.0f;
            mVec3_c efPos(mPos.x, height, 6500.0f);
            waterSplashEffect(efPos, 1.0f);
            changeState(StateID_Dive);
        } else if (waterRes == dBc_c::WATER_CHECK_YOGAN) {
            mSpeed.x = 0.0f;
            yoganEffect();
            changeState(StateID_YoganDive);
        } else if (waterRes == dBc_c::WATER_CHECK_POISON) {
            mSpeed.x = 0.0f;
            poisonEffect();
            changeState(StateID_YoganDive);
        }
    }
}

void daIce_c::initializeState_Dive() {
    dIceMng_c *iceMng = getManager();
    iceMng->set_2c(1);
    iceMng->mThawTimer = iceMng->mThawDuration;
    iceMng->stopMeltShake();

    mShake = false;
    mFlags &= ~(FLAG_BREAKABLE | FLAG_CARRYABLE);
    mBgCtr.mFlags = 0x408;
    mAccelF = 0.06f;
    mSpeedMax.x = 0.0f;
    mSpeed.y *= 0.8f;
    mAngle.z = 0;
    mTimer = 30;
}

void daIce_c::finalizeState_Dive() {
    mCc.mCcData.mAttack = CC_ATTACK_NONE;
    mCc.mCcData.mVsKind &= ~(BIT_FLAG(CC_KIND_BALLOON) | BIT_FLAG(CC_KIND_ITEM) | BIT_FLAG(CC_KIND_KILLER));
    mPlayerNo = -1;
}

void daIce_c::executeState_Dive() {
    float prevY = mPos.y;
    if (mSpeed.y < 0.0f && sLib::addCalc(&mSpeed.y, 0.0f, 0.085f, 0.5f, 0.0f) < 0.25f) {
        mSpeed.y = 0.0f;
    }
    calcSpeedX();
    posMove();
    mTimer--;
    if (mSpeed.y >= 0.0f && std::fabs(mSpeed.x) < mAccelF) {
        mCc.mCcData.mAttack = CC_ATTACK_NONE;
        mCc.mCcData.mCallback = ccCallBack_Water;
        mSpeed.x = 0.0f;
        changeState(StateID_Float);
        mStateMgr.refreshState();
    } else {
        if (mBc.checkFoot()) {
            mPos.y = prevY;
        }
        if (mBc.checkWall(nullptr)) {
            breakReq(mDirection ^ 1, mPlayerNo);
        }
    }
}

void daIce_c::initializeState_YoganDive() {
    dIceMng_c *iceMng = getManager();
    iceMng->set_2c(1);
    iceMng->mThawTimer = iceMng->mThawDuration;
    iceMng->stopMeltShake();
    mShake = false;
    mBgCtr.mFlags = 8;
    mFlags &= ~(FLAG_BREAKABLE | FLAG_CARRYABLE);
    mAccelF = 0.35f;
    mSpeedMax.x = 0.0f;
    mSpeed.y *= 0.25f;
    mPos.z = -2500.0f;
    mAngle.z = 0;
    mTimer = 30;
}

void daIce_c::finalizeState_YoganDive() {}

void daIce_c::executeState_YoganDive() {
    if (mSpeed.y < 0.0f && sLib::addCalc(&mSpeed.y, -0.33f, 0.3f, 0.75f, 0.0f) < 0.25f) {
        mSpeed.y = -0.33f;
    }
    calcSpeedX();
    posMove();
    float height = 0.0f;
    dBc_c::WATER_TYPE_e waterRes = dBc_c::checkWater(mPos.x, mPos.y, mLayer, &height);
    if (waterRes == dBc_c::WATER_CHECK_NONE && mPos.y + mSize.y < height) {
        dActor_c *parent = (dActor_c *) getConnectParent();
        if (parent != nullptr) {
            parent->deleteRequest();
        }
    } else {
        if (std::fabs(mSpeed.x) > 0.25f && mBc.checkWall(nullptr)) {
            breakReq(mDirection ^ 1, mPlayerNo);
        }
    }
}

void daIce_c::initializeState_Carry() {
    dIceMng_c *iceMng = getManager();
    iceMng->set_2c(1);
    iceMng->mThawTimer = iceMng->mThawDuration;
    iceMng->stopMeltShake();
    mShake = false;
    setCarryBc();
    mCc.mCcData.mAttack = CC_ATTACK_SHELL;
    mCc.mCcData.mVsKind &= ~BIT_FLAG(CC_KIND_ITEM);
    mCc.mCcData.mBase.mSize.set(mSize.x * 0.5f + 1.0f, mSize.y * 0.5f + 1.0f);
    mBgCtr.mFlags2 = 2;
    mBcPointHead.mFlags |= BIT_FLAG(20) | BIT_FLAG(23);
    mBc.mOwningPlrNo = mCarriedByPlrNo;
}

void daIce_c::finalizeState_Carry() {
    daPyMng_c::getPlayer(mCarriedByPlrNo)->cancelCarry(this);
    mCarryingFlags &= ~(CARRY_RELEASE | CARRY_THROW);
    mCc.mCcData.mVsKind |= BIT_FLAG(CC_KIND_ITEM);
    setBc();
}

void daIce_c::executeState_Carry() {
    dAcPy_c *player = daPyMng_c::getPlayer(mCarriedByPlrNo);
    u8 amiLine = 3;
    if (checkNetIn()) {
        if (mPos.z >= 0.0f) {
            amiLine = 1;
        } else {
            amiLine = 2;
        }
    }
    mCc.mAmiLine = amiLine;
    mBc.mAmiLine = amiLine;
    mBgCtr.mAmiLine = amiLine;
    if (mCarryingFlags & CARRY_RELEASE) {
        mDirection = mThrowDirection;
        mAccelY = -0.1875f;
        mPlayerNo = mCarriedByPlrNo;
        changeState(StateID_Throw);
        return;
    }

    mVec3_c delta = player->mPosDelta;
    u8 dir = !(delta.x >= 0.0f);
    getConnectParent(); // [Unused return value]
    getManager(); // [Unused return value]
    if (player->isStatus(daPlBase_c::STATUS_46) || delta.y > 0.0f) {
        mSpeed.y = 3.0f;
        bool headRes = mBc.checkHead(0);
        mSpeed.y = 0.0f;
        if (headRes) {
            mDirection = dir ^ 1;
            breakReq(dir, mCarriedByPlrNo);
            return;
        }
        BOOL playerTouchingCeiling = FALSE;
        if (checkPlAttach_Head(&playerTouchingCeiling) && playerTouchingCeiling != FALSE) {
            breakReq(dir, mCarriedByPlrNo);
            return;
        }
    }
    if (!player->isStatus(daPlBase_c::STATUS_46)) {
        if (mBc.checkWall(&delta.x)) {
            mDirection = dir ^ 1;
            mPlayerNo = mCarriedByPlrNo;
            changeState(StateID_Drop);
        } else {
            int res = 0;
            if (checkPlAttach_Wall(dir, &res) && res != 0) {
                mDirection = dir ^ 1;
                mPlayerNo = mCarriedByPlrNo;
                changeState(StateID_Drop);
            }
        }
    }
}

void daIce_c::initializeState_Drop() {
    const static float cs_drop_speed_x[] = { 1.25f, -1.25f };

    mBgCtr.mpCarryActor = nullptr;
    mBgCtr.mFlags |= BIT_FLAG(12);
    mSpeed.set(cs_drop_speed_x[mDirection], 0.0f, 0.0f);
    if (mPos.z > 2000.0f) {
        mPos.z = 2000.0f;
    }
    mAccelY = -0.1875f;
}

void daIce_c::finalizeState_Drop() {
    dIceMng_c *iceMng = getManager();
    iceMng->set_2c(0);
    iceMng->mThawTimer = iceMng->mThawDuration;
    iceMng->stopMeltShake();
    mCc.mCcData.mAttack = CC_ATTACK_NONE;
    mPlayerNo = -1;
}

void daIce_c::executeState_Drop() {
    calcSpeedY();
    posMove();
    getConnectParent(); // [Unused return value]
    dIceMng_c *iceMng = getManager();
    float height = 0.0f;
    dBc_c::WATER_TYPE_e waterRes = dBc_c::checkWater(mPos.x, mPos.y + mSize.y * 0.2f, mLayer, &height);
    if (waterRes == dBc_c::WATER_CHECK_WATER) {
        mCc.mCcData.mAttack = CC_ATTACK_NONE;
        mCc.mCcData.mCallback = ccCallBack_Water;
        iceMng->m_14 = 1;
        mVec3_c efPos(mPos.x, height, 6500.0f);
        waterSplashEffect(efPos, 1.0f);
        changeState(StateID_Dive);
    } else if (waterRes == dBc_c::WATER_CHECK_YOGAN) {
        mCc.release();
        yoganEffect();
        iceMng->m_14 = 1;
        changeState(StateID_YoganDive);
    } else if (waterRes == dBc_c::WATER_CHECK_POISON) {
        mCc.release();
        poisonEffect();
        iceMng->m_14 = 1;
        changeState(StateID_YoganDive);
    } else {
        if (mBc.checkFootEnm()) {
            breakReq(mDirection ^ 1, -1);
        } else if (mBc.checkWall(nullptr)) {
            mDirection ^= 1;
            mSpeed.x = -mSpeed.x;
        }
    }
}

void daIce_c::initializeState_Throw() {
    const static float cs_throw_speed[] = { 3.0f, -3.0f };
    const static float cs_throw_max_speed[] = { 4.0f, -4.0f };

    dAcPy_c *pl = daPyMng_c::getPlayer(mPlayerNo);

    float throwSpeed = pl->threeQuarterSpeedX() + cs_throw_speed[mDirection];
    float throwMaxSpeed = cs_throw_max_speed[mDirection];
    mAccelF = 0.0625f;
    mSpeedMax.x = throwMaxSpeed;

    // [Same deal as in dEnemyCarry_c::setThrowSpeed]
    if (throwSpeed < mSpeedMax.x) {
        throwSpeed = (throwSpeed > mSpeedMax.x) ? mSpeedMax.x : throwSpeed;
    } else if (throwSpeed > mSpeedMax.x) {
        throwSpeed = (throwSpeed < mSpeedMax.x) ? mSpeedMax.x : throwSpeed;
    }
    mSpeed.set(throwSpeed, -1.0f, 0.0f);

    clrComboCnt();
    mBgCtr.mFlags |= BIT_FLAG(12);
    mCc.mCcData.mAttack = CC_ATTACK_SHELL;
    mCc.mCcData.mVsKind |= BIT_FLAG(CC_KIND_BALLOON) | BIT_FLAG(CC_KIND_ITEM) | BIT_FLAG(CC_KIND_KILLER);
    mCc.mCcData.mVsDamage |= BIT_FLAG(CC_ATTACK_SHELL);
    mCc.mCcData.mVsDamage &= ~BIT_FLAG(CC_ATTACK_SPIN_LIFT_UP);
    mBcPointHead.mFlags |= BIT_FLAG(18) | BIT_FLAG(19) | BIT_FLAG(20) | BIT_FLAG(23);
    mBcPointFoot.mFlags |= BIT_FLAG(18) | BIT_FLAG(19);
    mBcPointWall.mFlags |= BIT_FLAG(18) | BIT_FLAG(19) | BIT_FLAG(20) | BIT_FLAG(23);
    if (mPos.z > 2000.0f) {
        mPos.z = 2000.0f;
    }
    mBc.mOwningPlrNo = mPlayerNo;
}

void daIce_c::finalizeState_Throw() {
    mBcPointHead.mFlags &= ~(BIT_FLAG(18) | BIT_FLAG(19) | BIT_FLAG(20) | BIT_FLAG(23));
    mBcPointFoot.mFlags &= ~(BIT_FLAG(18) | BIT_FLAG(19));
    mBcPointWall.mFlags &= ~(BIT_FLAG(18) | BIT_FLAG(19) | BIT_FLAG(20) | BIT_FLAG(23));
    mBc.mOwningPlrNo = -1;
    mBgCtr.mpCarryActor = nullptr;
}

void daIce_c::executeState_Throw() {
    calcSpeedX();
    calcSpeedY();
    posMove();
    dActor_c *parent = (dActor_c *) getConnectParent();
    getManager(); // [Unused return value]

    float height = 0.0f;
    dBc_c::WATER_TYPE_e waterRes = dBc_c::checkWater(mPos.x, mPos.y + mSize.y * 0.2f, mLayer, &height);
    if (waterRes == dBc_c::WATER_CHECK_WATER) {
        mVec3_c efPos(mPos.x, height, 6500.0f);
        waterSplashEffect(efPos, 1.0f);
        changeState(StateID_Dive);
    } else if (waterRes == dBc_c::WATER_CHECK_YOGAN) {
        mCc.release();
        yoganEffect();
        changeState(StateID_YoganDive);
    } else if (waterRes == dBc_c::WATER_CHECK_POISON) {
        mCc.release();
        poisonEffect();
        changeState(StateID_YoganDive);
    } else {
        bool isFoot = mBc.isFoot();
        if (mBc.checkFootEnm()) {
            if (!isFoot) {
                dAudio::SoundEffectID_t(SE_OBJ_PNGN_ICE_LAND).playMapSound(mPos, 0);
            }
            mSpeed.y = 0.0f;
            dAudio::SoundEffectID_t(SE_OBJ_PNGN_ICE_SLIDE).holdMapSound(mUniqueID, mPos, 0);
        }
        if (mBc.checkWall(nullptr)) {
            breakReq(mDirection ^ 1, mPlayerNo);
        }

        float loopX = dBgParameter_c::ms_Instance_p->getLoopScrollDispPosX(mPos.x);
        float endX = loopX + dBgParameter_c::ms_Instance_p->xSize();
        if (
            mPos.x < loopX - 64.0f ||
            mPos.x > endX + 64.0f
        ) {
            parent->deleteRequest();
        }
    }
}

void daIce_c::initializeState_Melt_Normal() {
    meltEffect();
    mBgCtr.release();
}

void daIce_c::finalizeState_Melt_Normal() {}

void daIce_c::executeState_Melt_Normal() {
    deleteRequest();
}

