#include <game/bases/d_actor/d_a_wm_kinoko_base.hpp>
#include <game/bases/d_actor/d_a_wm_map.hpp>
#include <game/wm_support/d_cs_seq_mng.hpp>
#include <game/common/d_info.hpp>
#include <game/common/d_mj2d_data.hpp>
#include <game/common/d_res_mng.hpp>
#include <game/common/d_s_chr_lib.hpp>
#include <game/common/d_wm/d_wm_effect_manager.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>
#include <game/wm_support/d_wm_seManager.hpp>

ACTOR_PROFILE(WM_KINOKO_BASE, daWmKinokoBase_c, 0);

const char *daWmKinokoBase_c::scResAnimNames[ANIM_COUNT] = {
    "cobKinokoAppear",
    "cobKinokoAppear"
};

daWmKinokoBase_c::daWmKinokoBase_c() {}
daWmKinokoBase_c::~daWmKinokoBase_c() {}

int daWmKinokoBase_c::create() {
    createModel();
    mClipSphere.set(mPos, 120.0f);

    initState();
    calcModel();

    return SUCCEEDED;
}

int daWmKinokoBase_c::execute() {
    vf_7c();

    dCsSeqMng_c *csSeqMng = dCsSeqMng_c::ms_instance;
    demoExecute(csSeqMng->GetCutName(), csSeqMng->m_164);

    if (GetCourseNo() != dWmLib::c_StartPointKinokoHouseID && mResNodeIdx >= 0) {
        daWmMap_c::m_instance->GetNodePos(mResNodeIdx, mPos);
    }

    mAnimChr[KINOKO_APPEAR].play();
    mAnimChr[KINOKO_TRUNK_APPEAR].play();
    mModel.play();

    calcModel();
    return SUCCEEDED;
}

int daWmKinokoBase_c::draw() {
    mModel.entry();
    return SUCCEEDED;
}

int daWmKinokoBase_c::doDelete() {
    return SUCCEEDED;
}

void daWmKinokoBase_c::createModel() {
    setResNames();

    mAllocator.createFrmHeap();
    mResFile = nw4r::g3d::ResFile(dResMng_c::m_instance->getRes(mpResFileName, "g3d/model.brres"));
    mAnimResFile = nw4r::g3d::ResFile(dResMng_c::m_instance->getRes("cobKinokoRed", "g3d/model.brres"));

    nw4r::g3d::ResMdl resMdl = mResFile.GetResMdl(mpResFileName);
    mModel.create(resMdl, &mAllocator, nw4r::g3d::ScnMdl::BUFFER_RESMATMISC | nw4r::g3d::ScnMdl::ANM_VIS);

    static const m3d::playMode_e scPlayModes[ANIM_COUNT] = {
        m3d::FORWARD_ONCE, m3d::FORWARD_ONCE
    };

    for (int i = 0; i < ANIM_COUNT; i++) {
        nw4r::g3d::ResAnmChr resAnmChr = mAnimResFile.GetResAnmChr(mpResAnimNames[i]);
        mAnimChr[i].create(resMdl, resAnmChr, &mAllocator, nullptr);
        mAnimChr[i].setAnm(mModel, resAnmChr, scPlayModes[i]);
        mAnimChr[i].setRate(0.0f);
        mAnimChr[i].setFrame(mAnimChr[KINOKO_APPEAR].mFrameMax - 1.0f); // [Bug? Should probably be mAnimChr[i]]
    }

    mAnimChrBlend.create(resMdl, 8, &mAllocator, nullptr); // [Oversight: count should be 2]
    mAnimChrBlend.attach(0, &mAnimChr[KINOKO_APPEAR], 1.0f);
    mAnimChrBlend.attach(1, &mAnimChr[KINOKO_TRUNK_APPEAR], 1.0f);
    mModel.setAnm(mAnimChrBlend, 1.0f);

    dsChrLib::releaseAnim(&mAnimChr[KINOKO_APPEAR]);
    dsChrLib::releaseAnim(&mAnimChr[KINOKO_TRUNK_APPEAR]);

    dsChrLib::bindAnimToNode(&mModel, &mAnimChr[KINOKO_APPEAR], "kinoko", nw4r::g3d::AnmObjChr::BIND_ONE);
    dsChrLib::bindAnimToNode(&mModel, &mAnimChr[KINOKO_TRUNK_APPEAR], "trunk", nw4r::g3d::AnmObjChr::BIND_ONE);

    if (IsCourseClear() && !IsCourseFirstOmoteClear() && !IsCourseFirstUraClear()) {
        mAnimChr[KINOKO_APPEAR].setFrame(0.0f);
    }

    if (dWmLib::IsAllComplete() && GetCourseNo() != dWmLib::c_StartPointKinokoHouseID) {
        mAnimChr[KINOKO_APPEAR].setFrame(mAnimChr->mFrameMax - 1.0f);
    }

    dWmActor_c::setSoftLight_MapObj(mModel);
    mAllocator.adjustFrmHeap();
}

void daWmKinokoBase_c::calcModel() {
    mVec3_c pos = mPos;
    mAng3_c angle = mAngle;
    mMatrix.trans(pos);
    mMatrix.ZXYrotM(angle);
    mModel.setLocalMtx(&mMatrix);
    mModel.setScale(mScale);
    mModel.calc(false);
}

void daWmKinokoBase_c::initState() {}

void daWmKinokoBase_c::demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) {
    if (cutsceneCommandId == dWmDemo::CUTSCENE_CMD_NONE) {
        return;
    }

    if (isFirstFrame) {
        switch (cutsceneCommandId) {
            case dWmDemo::CUTSCENE_CMD_KINOKO_HOUSE_DISAPPEAR:
                if (
                    (!dWmLib::IsAllComplete() || GetCourseNo() == dWmLib::c_StartPointKinokoHouseID) &&
                    IsCourseFirstClear()
                ) {
                    mAnimChr[KINOKO_APPEAR].mPlayMode = m3d::FORWARD_ONCE;
                    mAnimChr[KINOKO_APPEAR].setRate(-1.0f);
                    mAnimChr[KINOKO_APPEAR].setFrame(mAnimChr[KINOKO_APPEAR].mFrameMax - 1.0f);

                    // If the house is on the start node, make the trunk disappear too
                    if (GetCourseNo() == dWmLib::c_StartPointKinokoHouseID) {
                        mAnimChr[KINOKO_TRUNK_APPEAR].mPlayMode = m3d::FORWARD_ONCE;
                        mAnimChr[KINOKO_TRUNK_APPEAR].setRate(-1.0f);
                        mAnimChr[KINOKO_TRUNK_APPEAR].setFrame(mAnimChr[KINOKO_TRUNK_APPEAR].mFrameMax - 1.0f);
                    }

                    dWmEffectManager_c::getInstance()->createEffect(dWmEffectManager_c::WM_EFFECT_KINOKO_HOUSE, &mModel, getNodeName(), nullptr, nullptr);
                    dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_KINOHOUSE_DISAPP, mPos, 1);
                }

                break;

            case dWmDemo::CUTSCENE_CMD_KINOKO_HOUSE_APPEAR:
                if (
                    GetCourseNo() == dWmLib::c_StartPointKinokoHouseID &&
                    !IsCourseClear() &&
                    ACTOR_PARAM(CreateStartKinokoHouse)
                ) {
                    mAnimChr[KINOKO_APPEAR].setRate(1.0f);
                    mAnimChr[KINOKO_APPEAR].setFrame(0.0f);
                    mAnimChr[KINOKO_APPEAR].mPlayMode = m3d::FORWARD_ONCE;

                    mAnimChr[KINOKO_TRUNK_APPEAR].setRate(1.0f);
                    mAnimChr[KINOKO_TRUNK_APPEAR].setFrame(0.0f);
                    mAnimChr[KINOKO_TRUNK_APPEAR].mPlayMode = m3d::FORWARD_ONCE;

                    mVisible = true;

                    dWmEffectManager_c::getInstance()->createEffect(dWmEffectManager_c::WM_EFFECT_KINOKO_HOUSE, &mModel, getNodeName(), nullptr, nullptr);
                    dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_KINOHOUSE_APP, mPos, 1);
                    dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_GEN_NEW_COURSE, mPos, 1);
                    mCutsceneTimer = 60;
                } else {
                    setCutEnd();
                }

                break;

            default:
                break;
        }
    }

    switch (cutsceneCommandId) {
        case dWmDemo::CUTSCENE_CMD_3:
            setCutEnd();
            break;

        case dWmDemo::CUTSCENE_CMD_KINOKO_HOUSE_APPEAR:
            if (mAnimChr[KINOKO_APPEAR].isStop()) {
                if (mCutsceneTimer > 0) {
                    mCutsceneTimer--;
                } else {
                    setCutEnd();
                }
            }

            break;

        case dWmDemo::CUTSCENE_CMD_KINOKO_HOUSE_DISAPPEAR:
            if (IsCourseFirstClear()) {
                if (mAnimChr[KINOKO_APPEAR].isStop()) {
                    if (GetCourseNo() == dWmLib::c_StartPointKinokoHouseID) {
                        mVisible = false;
                        dWmLib::clearZoromeTime();
                        dInfo_c::m_instance->mStartPointKinokoHouseKind = dWmLib::getStartPointKinokoHouseKindNum();
                        dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_NONE);
                    }

                    mIsCutEnd = true;
                }
            } else {
                mIsCutEnd = true;
            }

            break;

        default:
            mIsCutEnd = true;
            break;
    }
}
