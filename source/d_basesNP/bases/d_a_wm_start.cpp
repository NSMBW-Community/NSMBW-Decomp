#include <game/bases/d_a_wm_start.hpp>
#include <game/bases/d_a_wm_map.hpp>
#include <game/bases/d_a_wm_player.hpp>
#include <game/bases/d_cs_seq_manager.hpp>
#include <game/bases/d_mj2d_data.hpp>
#include <game/bases/d_res_mng.hpp>
#include <game/bases/d_w_camera.hpp>
#include <game/bases/d_wm_effect_manager.hpp>
#include <game/bases/d_wm_lib.hpp>
#include <game/sLib/s_GlobalData.hpp>

ACTOR_PROFILE(WM_START, daWmStart_c, 0);

template <>
const daWmStart_c::GlobalData_t sGlobalData_c<daWmStart_c>::mData = {
    .mCameraParams = { 0.1f, 12.0f, 1.0f, 0.0f },
};

daWmStart_c::daWmStart_c() : mIsKinokoKindSet(false) {}
daWmStart_c::~daWmStart_c() {}

int daWmStart_c::create() {
    createModel();
    mClipSphere.set(mPos, 50.0f);
    calcModel();

    daWmMap_c::m_instance->mModels[daWmMap_c::m_instance->currIdx].setStartKinokoShadow(false);

    if (IsCourseClear() && !IsCourseFirstClear() && dWmLib::getStartPointKinokoHouseKindNum() != dMj2dGame_c::TOAD_HOUSE_NONE) {
        dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_NONE);
    }

    if (ACTOR_PARAM(CreateStartNode)) {
        if (!IsCourseClear() || IsCourseFirstClear()) {
            setupObjects();
        } else if (IsCourseFirstOmoteClear()) {
            mVec3_c kinokoHousePos;
            mpCourseObj = nullptr;

            if (ACTOR_PARAM(ArrowDir) != RIGHT) {
                GetNodePos("s1", kinokoHousePos);
            } else {
                GetNodePos("s0", kinokoHousePos);
            }

            if (dWmLib::isStartPointKinokoHouseStar()) {
                u32 param = ACTOR_PARAM_GEN(dWmObjActor_c, CourseNo, dWmLib::c_StartPointKinokoHouseID);
                mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_STAR, this, param, &kinokoHousePos, nullptr);
            } else if (dWmLib::isStartPointKinokoHouseRed()) {
                u32 param = ACTOR_PARAM_GEN(dWmObjActor_c, CourseNo, dWmLib::c_StartPointKinokoHouseID);
                mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_RED, this, param, &kinokoHousePos, nullptr);
            } else if (dWmLib::isStartPointKinokoHouse1up()) {
                u32 param = ACTOR_PARAM_GEN(dWmObjActor_c, CourseNo, dWmLib::c_StartPointKinokoHouseID);
                mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_1UP, this, param, &kinokoHousePos, nullptr);
            }
        } else {
            mpKinokoHouseObj = nullptr;
            mpCourseObj = nullptr;
        }
    } else {
        mpKinokoHouseObj = nullptr;
        mpCourseObj = nullptr;
        if (!IsCourseClear()) {
            setupKinokoHouseKind();
        }

        mVisible = false;
    }

    mCutsceneTimer = 0;
    return SUCCEEDED;
}

void daWmStart_c::setupObjects() {
    mVec3_c kinokoHousePos;

    if (ACTOR_PARAM(ArrowDir) != RIGHT) {
        GetNodePos("s1", kinokoHousePos);
    } else {
        GetNodePos("s0", kinokoHousePos);
    }

    if (dWmLib::getStartPointKinokoHouseKindNum() == dMj2dGame_c::TOAD_HOUSE_NONE && !IsCourseFirstClear()) {
        int zoromeTime = dWmLib::getZoromeTime();
        mNewKinokoHouse = true;

        daWmMap_c::m_instance->mModels[daWmMap_c::m_instance->currIdx].setStartKinokoShadow(false);

        u32 param = ACTOR_PARAM_GEN(dWmObjActor_c, CourseNo, dWmLib::c_StartPointKinokoHouseID);
        u32 kinokoHouseParam = ACTOR_PARAM_GEN(daWmKinokoBase_c, CourseNo, dWmLib::c_StartPointKinokoHouseID) |
                               ACTOR_PARAM_GEN(daWmKinokoBase_c, CreateStartKinokoHouse, true);

        if (zoromeTime == 0) {
            if (dWmLib::IsSingleEntry()) {
                mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_1UP, this, kinokoHouseParam, &kinokoHousePos, nullptr);
                mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
                mpKinokoHouseObj->mVisible = false;
                mpCourseObj->mVisible = false;
            } else {
                mpKinokoHouseObj = nullptr;
                mpCourseObj = nullptr;
            }
        } else if (zoromeTime == 9) {
            mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_STAR, this, kinokoHouseParam, &kinokoHousePos, nullptr);
            mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
            mpKinokoHouseObj->mVisible = false;
            mpCourseObj->mVisible = false;
        } else if (zoromeTime >= 3) {
            mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_RED, this, kinokoHouseParam, &kinokoHousePos, nullptr);
            mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
            mpKinokoHouseObj->mVisible = false;
            mpCourseObj->mVisible = false;
        } else if (zoromeTime >= 1) {
            mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_1UP, this, kinokoHouseParam, &kinokoHousePos, nullptr);
            mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
            mpKinokoHouseObj->mVisible = false;
            mpCourseObj->mVisible = false;
        }
    } else {
        mNewKinokoHouse = false;
        u32 param = dWmLib::c_StartPointKinokoHouseID;
        daWmMap_c::m_instance->mModels[daWmMap_c::m_instance->currIdx].setStartKinokoShadow(true);

        if (dWmLib::isStartPointKinokoHouseStar()) {
            mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_STAR, this, param, &kinokoHousePos, nullptr);
            mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
            mVisible = false;
        } else if (dWmLib::isStartPointKinokoHouseRed()) {
            mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_RED, this, param, &kinokoHousePos, nullptr);
            mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
            mVisible = false;
        } else if (dWmLib::isStartPointKinokoHouse1up()) {
            mpKinokoHouseObj = (daWmKinokoBase_c *) dWmActor_c::construct(fProf::WM_KINOKO_1UP, this, param, &kinokoHousePos, nullptr);
            mpCourseObj = (dWmObjActor_c *) dWmActor_c::construct(fProf::WM_COURSE, this, param, &mPos, nullptr);
            mVisible = false;
        }
    }

    setupKinokoHouseKind();
}

void daWmStart_c::setupKinokoHouseKind() {
    if (dWmLib::getStartPointKinokoHouseKindNum() == dMj2dGame_c::TOAD_HOUSE_NONE && !IsCourseFirstClear()) {
        int zoromeTime = dWmLib::getZoromeTime();

        if (zoromeTime == 0) {
            if (dWmLib::IsSingleEntry()) {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_GREEN_R);
                mIsKinokoKindSet = true;
            }
        } else if (zoromeTime == 9) {
            if (dWmLib::IsSingleEntry()) {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_YELLOW_R);
            } else {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_YELLOW);
            }

            mIsKinokoKindSet = true;
        } else if (zoromeTime >= 3) {
            if (dWmLib::IsSingleEntry()) {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_RED_R);
            } else {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_RED);
            }

            mIsKinokoKindSet = true;
        } else if (zoromeTime >= 1) {
            if (dWmLib::IsSingleEntry()) {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_GREEN_R);
            } else {
                dWmLib::setStartPointKinokoHouseKindNum(dMj2dGame_c::TOAD_HOUSE_GREEN);
            }

            mIsKinokoKindSet = true;
        }
    }
}

int daWmStart_c::execute() {
    dCsSeqMng_c *csSeqMng = dCsSeqMng_c::ms_instance;
    processCutsceneCommand(csSeqMng->GetCutName(), csSeqMng->m_164);

    daWmMap_c::m_instance->GetNodePos(mResNodeIdx, mPos);
    calcModel();

    mAnimTexPat.play();
    return SUCCEEDED;
}

int daWmStart_c::draw() {
    mModel.entry();
    return SUCCEEDED;
}

int daWmStart_c::doDelete() {
    return SUCCEEDED;
}

void daWmStart_c::createModel() {
    mAllocator.createFrmHeap(-1, mHeap::g_gameHeaps[mHeap::GAME_HEAP_DEFAULT], nullptr, 0x20);
    mResFile = dResMng_c::m_instance->getRes("cobStart", "g3d/model.brres");

    nw4r::g3d::ResMdl resMdl = mResFile.GetResMdl("cobStart");
    mModel.create(resMdl, &mAllocator, nw4r::g3d::ScnMdl::BUFFER_RESMATMISC);

    nw4r::g3d::ResAnmTexPat resAnmTexPat = mResFile.GetResAnmTexPat("cobStart");
    mAnimTexPat.create(resMdl, resAnmTexPat, &mAllocator, nullptr, 1);
    mModel.setAnm(mAnimTexPat);
    mAnimTexPat.setRate(0.0f, 0);

    int arrowDir = ACTOR_PARAM(ArrowDir);
    if (arrowDir == RIGHT) {
        mAnimTexPat.setFrame(0.0f, 0);
    } else if (arrowDir == UP) {
        mAnimTexPat.setFrame(1.0f, 0);
    }

    dWmActor_c::setSoftLight_MapObj(mModel);
    mAllocator.adjustFrmHeap();
}

void daWmStart_c::calcModel() {
    mVec3_c pos = mPos;
    mAng3_c angle = mAngle;
    mMatrix.trans(pos);
    mMatrix.ZXYrotM(angle);
    mModel.setLocalMtx(&mMatrix);
    mModel.setScale(mScale);
    mModel.calc(false);
}

void daWmStart_c::processCutsceneCommand(int cutsceneCommandId, bool isFirstFrame) {
    if (cutsceneCommandId == dCsSeqMng_c::CUTSCENE_CMD_NONE) {
        return;
    }

    dWCamera_c *camera = dWCamera_c::m_instance;

    if (isFirstFrame) {
        switch (cutsceneCommandId) {
            case dCsSeqMng_c::CUTSCENE_CMD_96:
                if (mpCourseObj != nullptr && mNewKinokoHouse) {
                    mCameraPos = daWmPlayer_c::ms_instance->m_29c->vf30();
                    camera->m_604 = 2;
                    camera->m_5F4 = &mCameraPos;
                    camera->m_5F0 = 0;
                    camera->m_624 = 0;
                    camera->m_608 = 0;
                    camera->m_71C = GLOBAL_DATA.mCameraParams;
                    mCutsceneTimer = 30;
                } else {
                    setCutEnd();
                }

                break;

            case dCsSeqMng_c::CUTSCENE_CMD_KINOKO_HOUSE_APPEAR:
                if (mpCourseObj != nullptr && mNewKinokoHouse) {
                    mVisible = false;
                    mpCourseObj->mVisible = true;
                    dWmEffectManager_c::m_pInstance->createEffect(dWmEffectManager_c::WM_EFFECT_POINT_LIGHT, mpCourseObj->mPos, nullptr, nullptr);
                    mpKinokoHouseObj->mVisible = true;
                    mCutsceneTimer = 0;
                }

                break;

            case dCsSeqMng_c::CUTSCENE_CMD_KINOKO_HOUSE_DISAPPEAR:
                if (mpCourseObj != nullptr && !mNewKinokoHouse && IsCourseFirstClear()) {
                    mVisible = true;
                    mpCourseObj->mVisible = false;
                    mCutsceneTimer = 0;
                }

                break;

            case dCsSeqMng_c::CUTSCENE_CMD_98:
                if (mpCourseObj != nullptr && mNewKinokoHouse) {
                    camera->m_604 = 7;
                    mVec3_c empty;
                    camera->m_5F4 = &empty; // [nice memory leak]
                    camera->m_5F0 = 0;
                    camera->m_624 = 0;
                    camera->m_608 = 0;
                    camera->m_71C = GLOBAL_DATA.mCameraParams;
                    mCutsceneTimer = 30;
                } else {
                    setCutEnd();
                }

                break;

            default:
                break;
        }
    }

    switch (cutsceneCommandId) {
        case dCsSeqMng_c::CUTSCENE_CMD_96:
            if (camera->m_5F4 == nullptr) {
                if (mCutsceneTimer > 0) {
                    mCutsceneTimer--;
                } else {
                    setCutEnd();
                }
            }

            break;

        case dCsSeqMng_c::CUTSCENE_CMD_KINOKO_HOUSE_APPEAR:
            if (mpCourseObj != nullptr && mNewKinokoHouse) {
                if (mCutsceneTimer > 0) {
                    mCutsceneTimer--;
                } else {
                    daWmMap_c::m_instance->mModels[daWmMap_c::m_instance->currIdx].setStartKinokoShadow(true);
                    setCutEnd();
                }
            } else {
                setCutEnd();
            }

            break;

        case dCsSeqMng_c::CUTSCENE_CMD_KINOKO_HOUSE_DISAPPEAR:
            if (mpCourseObj != nullptr && IsCourseFirstClear()) {
                if (mCutsceneTimer > 0) {
                    mCutsceneTimer--;
                } else {
                    daWmMap_c::m_instance->mModels[daWmMap_c::m_instance->currIdx].setStartKinokoShadow(false);
                    setCutEnd();
                }
            } else {
                setCutEnd();
            }

            break;

        case dCsSeqMng_c::CUTSCENE_CMD_98:
            if (camera->m_5F4 == nullptr && camera->m_4ec == camera->m_4e0) {
                if (mCutsceneTimer > 0) {
                    mCutsceneTimer--;
                } else {
                    setCutEnd();
                }
            }

            break;

        default:
            mIsCutEnd = true;
            break;
    }
}
