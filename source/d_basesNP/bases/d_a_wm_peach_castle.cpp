#include <game/bases/d_actor/d_a_wm_peach_castle.hpp>
#include <game/bases/d_actor/d_a_wm_player.hpp>
#include <game/bases/d_actor/d_a_wm_map.hpp>
#include <game/wm_support/d_cs_seq_mng.hpp>
#include <game/common/d_info.hpp>
#include <game/common/d_res_mng.hpp>
#include <game/common/d_s_chr_lib.hpp>
#include <game/common/d_save_mng.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>
#include <game/wm_support/d_wm_seManager.hpp>

ACTOR_PROFILE(WM_PEACH_CASTLE, daWmPeachCastle_c, 0);

daWmPeachCastle_c::daWmPeachCastle_c() {}
daWmPeachCastle_c::~daWmPeachCastle_c() {}

int daWmPeachCastle_c::create() {
    createModel();
    calcModel();

    initState();
    mClipSphere.set(mPos, 200.0f);

    return SUCCEEDED;
}

int daWmPeachCastle_c::execute() {
    dCsSeqMng_c *csSeqMng = dCsSeqMng_c::ms_instance;
    demoExecute(csSeqMng->GetCutName(), csSeqMng->m_164);

    daWmMap_c::m_instance->GetNodePos(mResNodeIdx, mPos);
    calcModel();

    for (int i = 0; i < ANIM_COUNT; i++) {
        mChrAnim[i].play();
    }

    return SUCCEEDED;
}

int daWmPeachCastle_c::draw() {
    mModel.entry();
    return SUCCEEDED;
}

void daWmPeachCastle_c::initState() {
    initFlagAnim();
    mModel.setAnm(mChrBlendAnim);
    initUnk();
    if (GetCurrentPlayResultStatus() != dWmLib::PLAY_RESULT_NOT_CURRENT_COURSE) {
        dCsSeqMng_c::ms_instance->OrderDemo(dCsSeqMng_c::SMC_DEMO_CASTLE_CLR, this, daWmPlayer_c::ms_instance, dCsSeqMng_c::PRIORITY_HIGH);
    }
}

void daWmPeachCastle_c::initUnk() {
    mUnk2B8 = 0;
}

int daWmPeachCastle_c::doDelete() {
    return SUCCEEDED;
}

void daWmPeachCastle_c::createModel() {
    mAllocator.createFrmHeap();
    mResFile = dResMng_c::m_instance->getRes("cobPeachCastle", "g3d/model.brres");

    nw4r::g3d::ResMdl resMdl = mResFile.GetResMdl("cobPeachCastle");
    mModel.create(resMdl, &mAllocator, nw4r::g3d::ScnMdl::BUFFER_RESMATMISC);

    static const char *scResAnmNames[ANIM_COUNT] = {
        "cobPeachCastleFlag",
        "cobPeachCastleOpen",
        "cobPeachCastleClose"
    };

    static const m3d::playMode_e scPlayModes[ANIM_COUNT] = {
        m3d::FORWARD_LOOP,
        m3d::FORWARD_ONCE,
        m3d::FORWARD_ONCE
    };

    for (int i = 0; i < ANIM_COUNT; i++) {
        nw4r::g3d::ResAnmChr resAnmChr = mResFile.GetResAnmChr(scResAnmNames[i]);
        mChrAnim[i].create(resMdl, resAnmChr, &mAllocator, nullptr);
        mChrAnim[i].mPlayMode = scPlayModes[i];
        mChrAnim[i].setRate(0.0f);
        mChrAnim[i].setFrame(0.0f);
    }

    mChrBlendAnim.create(resMdl, 8, &mAllocator, nullptr);
    dWmActor_c::setSoftLight_MapObj(mModel);
    mAllocator.adjustFrmHeap();
}

void daWmPeachCastle_c::calcModel() {
    mVec3_c pos = mPos;
    mAng3_c angle = mAngle;
    mMatrix.trans(pos);
    mMatrix.ZXYrotM(angle);
    mModel.setLocalMtx(&mMatrix);
    mModel.setScale(mScale);
    mModel.calc(false);
}

void daWmPeachCastle_c::demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) {
    if (cutsceneCommandId == dWmDemo::CUTSCENE_CMD_NONE) {
        return;
    }

    if (!isStaff()) {
        mIsCutEnd = true;
        return;
    }

    if (isFirstFrame) {
        switch (cutsceneCommandId) {
            case dWmDemo::CUTSCENE_CMD_17:
            case dWmDemo::CUTSCENE_CMD_19:
                initDoorOpenAnim();
                mChrAnim[cobPeachCastleOpen].setFrame(0.0f);
                mChrAnim[cobPeachCastleOpen].setRate(2.4f);
                dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_OPEN_PEACH, mPos, 1);
                break;

            case dWmDemo::CUTSCENE_CMD_78:
                ensureCourseClear();

            case dWmDemo::CUTSCENE_CMD_20:
                initDoorCloseAnim();
                mChrAnim[cobPeachCastleClose].setFrame(0.0f);
                mChrAnim[cobPeachCastleClose].setRate(1.0f);
                dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_CLOSE_PEACH, mPos, 1);
                break;

            default:
                break;
        }
    }

    switch (cutsceneCommandId) {
        case dWmDemo::CUTSCENE_CMD_17:
        case dWmDemo::CUTSCENE_CMD_19:
            if (mChrAnim[cobPeachCastleOpen].isStop()) {
                mIsCutEnd = true;
            }
            break;

        case dWmDemo::CUTSCENE_CMD_78:
        case dWmDemo::CUTSCENE_CMD_20:
            if (mChrAnim[cobPeachCastleClose].isStop()) {
                mIsCutEnd = true;
            }
            break;

        default:
            mIsCutEnd = true;
            break;
    }
}

void daWmPeachCastle_c::initFlagAnim() {
    static const char *scNodeNames[] = {
        // clang-format off
        "FlagA0", "FlagA1", "FlagA2",
        "FlagB0", "FlagB1", "FlagB2",
        "FlagC0", "FlagC1", "FlagC2",
        "FlagD0", "FlagD1", "FlagD2",
        "FlagE0", "FlagE1", "FlagE2",
        // clang-format on
    };

    dsChrLib::releaseAnim(&mChrAnim[cobPeachCastleFlag]);
    dsChrLib::bindAnimToNodeList(&mModel, &mChrAnim[cobPeachCastleFlag], ARRAY_SIZE(scNodeNames), scNodeNames, nw4r::g3d::AnmObjChr::BIND_ONE);
    mChrAnim[cobPeachCastleFlag].setRate(1.0f);
    mChrBlendAnim.attach(0, &mChrAnim[cobPeachCastleFlag], 1.0f);
}

const char *daWmPeachCastle_c::smc_doorNodeNames[] = {
    "LeftDoor",
    "RightDoor"
};

void daWmPeachCastle_c::initDoorOpenAnim() {
    dsChrLib::releaseAnim(&mChrAnim[cobPeachCastleOpen]);
    dsChrLib::bindAnimToNodeList(&mModel, &mChrAnim[cobPeachCastleOpen], ARRAY_SIZE(smc_doorNodeNames), smc_doorNodeNames, nw4r::g3d::AnmObjChr::BIND_ONE);
    mChrAnim[cobPeachCastleOpen].setRate(0.0f);
    mChrAnim[cobPeachCastleOpen].setFrame(0.0f);
    mChrBlendAnim.attach(1, &mChrAnim[cobPeachCastleOpen], 1.0f);
}

void daWmPeachCastle_c::initDoorCloseAnim() {
    dsChrLib::releaseAnim(&mChrAnim[cobPeachCastleClose]);
    dsChrLib::bindAnimToNodeList(&mModel, &mChrAnim[cobPeachCastleClose], ARRAY_SIZE(smc_doorNodeNames), smc_doorNodeNames, nw4r::g3d::AnmObjChr::BIND_ONE);
    mChrAnim[cobPeachCastleClose].setRate(0.0f);
    mChrAnim[cobPeachCastleClose].setFrame(0.0f);
    mChrBlendAnim.attach(1, &mChrAnim[cobPeachCastleClose], 1.0f);
}

void daWmPeachCastle_c::ensureCourseClear() {
    if (!IsCourseClear()) {
        dMj2dGame_c *save = dSaveMng_c::m_instance->getSaveGame(-1);
        save->onCourseDataFlag(WORLD_1, STAGE_PEACH_CASTLE, dMj2dGame_c::GOAL_NORMAL);
        dInfo_c::m_instance->m_60 = 2;
    }
}
