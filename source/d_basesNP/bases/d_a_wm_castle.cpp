#include <game/bases/d_actor/d_a_wm_castle.hpp>
#include <game/bases/d_actor/d_a_wm_map.hpp>
#include <game/bases/d_actor/d_a_wm_player.hpp>
#include <game/common/d_res_mng.hpp>
#include <game/common/d_wm/d_wm_effect_manager.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>
#include <game/wm_support/d_wm_seManager.hpp>

ACTOR_PROFILE(WM_CASTLE, daWmCastle_c, 0);

template <>
const daWmCastleAdjMembers_c mADJValue_c<daWmCastleAdjMembers_c>::m_member = {
    .mUnk00 = 100.0f,
    .mUnk04 = 0.4f,
    .mOffset = mVec3_c(0.0f, 100.0f, 50.0f),
    .mUnk14 = 10.0f,
    .mUnk18 = 0.0f
};

daWmCastle_c::daWmCastle_c() : mCutsceneTimer(0) {}
daWmCastle_c::~daWmCastle_c() {}

int daWmCastle_c::create() {
    createModel();

    mClipSphere.set(mPos, 250.0f);

    calcModel();
    initState();

    return SUCCEEDED;
}

int daWmCastle_c::execute() {
    static const ProcFunc Proc_tbl[PROC_COUNT] = {
        &daWmCastle_c::mode_exec
    };

    demoExecute(dCsSeqMng_c::getInstance()->GetCutName(), dCsSeqMng_c::getInstance()->m_164);
    (this->*Proc_tbl[mCurrProc])();

    daWmMap_c::m_instance->GetNodePos(mResNodeIdx, mPos);
    mModel.play();
    calcModel();

    return SUCCEEDED;
}

int daWmCastle_c::draw() {
    mModel.entry();
    return SUCCEEDED;
}

int daWmCastle_c::doDelete() {
    return SUCCEEDED;
}

void daWmCastle_c::createModel() {
    mAllocator.createFrmHeap();
    mResFile = dResMng_c::m_instance->getRes("cobCastle", "g3d/model.brres");

    nw4r::g3d::ResMdl resMdl = mResFile.GetResMdl("cobCastle");
    mModel.create(resMdl, &mAllocator, nw4r::g3d::ScnMdl::BUFFER_RESMATMISC, 1);

    static const char *scResAnmNames[ANIM_COUNT] = {
        "cobCastleOpen",
        "cobCastleClose",
        "cobCastleOut",
        "cobCastleShake"
    };

    static const m3d::playMode_e scPlayModes[ANIM_COUNT] = {
        m3d::FORWARD_ONCE,
        m3d::FORWARD_ONCE,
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

    dWmActor_c::setSoftLight_MapObj(mModel);
    mAllocator.adjustFrmHeap();
}

void daWmCastle_c::calcModel() {
    mVec3_c pos = mPos;
    mAng3_c angle = mAngle;
    mMatrix.trans(pos);
    mMatrix.ZXYrotM(angle);
    mModel.setLocalMtx(&mMatrix);
    mModel.setScale(mScale);
    mModel.calc(false);
}

void daWmCastle_c::initState() {
    mHasSurrender = false;

    dCsSeqMng_c *csSeqMng = dCsSeqMng_c::getInstance();
    daWmPlayer_c *wmPlayer = daWmPlayer_c::ms_instance;

    mCutsceneId = dCsSeqMng_c::SMC_NONE;
    mIsOpen = false;

    if (IsCourseClear()) {
        switch (GetCurrentPlayResultStatus()) {
            case dWmLib::PLAY_RESULT_FAILED:
                if (!IsCourseOtasukeClear()) {
                    mCutsceneId = dCsSeqMng_c::SMC_DEMO_CASTLE_FAIL2;
                } else {
                    mCutsceneId = dCsSeqMng_c::SMC_DEMO_CASTLE_FAIL;
                }

                createSurrender();
                break;

            case dWmLib::PLAY_RESULT_COMPLETED_NORMAL_FIRST:
            case dWmLib::PLAY_RESULT_COMPLETED_SECRET_FIRST:
            case dWmLib::PLAY_RESULT_COMPLETED_NORMAL_FIRST_SUPER_GUIDE:
                mModel.setAnm(mChrAnim[cobCastleOpen]);
                mChrAnim[cobCastleOpen].setFrame(0.0f);

                if (IsCourseFirstClear()) {
                    if (dWmLib::hasKoopaShipStop()) {
                        if (dWmLib::isKoopaShipOnCurrentWorld()) {
                            mCutsceneId = dCsSeqMng_c::SMC_DEMO_W3_CASTLE_CLR;
                        } else {
                            mCutsceneId = dCsSeqMng_c::SMC_DEMO_CASTLE_CLR;
                        }
                    } else {
                        mCutsceneId = dCsSeqMng_c::SMC_DEMO_W1_CASTLE_CLR;
                    }
                } else {
                    mCutsceneId = dCsSeqMng_c::SMC_DEMO_CASTLE_CLR;
                }

                createSurrender();
                break;

            case dWmLib::PLAY_RESULT_COMPLETED_ALREADY_CLEARED:
            case dWmLib::PLAY_RESULT_COMPLETED_ALREADY_CLEARED_SUPER_GUIDE:
                mModel.setAnm(mChrAnim[cobCastleOpen]);
                mChrAnim[cobCastleOpen].setFrame(0.0f);
                mCutsceneId = dCsSeqMng_c::SMC_DEMO_CASTLE_CLR;
                createSurrender();
                break;

            case dWmLib::PLAY_RESULT_ABANDONED:
            case dWmLib::PLAY_RESULT_NOT_CURRENT_COURSE:
                if (!IsCourseOtasukeClear()) {
                    mIsOpen = true;
                    mModel.setAnm(mChrAnim[cobCastleOpen]);
                    mChrAnim[cobCastleOpen].setFrame(mChrAnim[cobCastleOpen].mFrameMax - 1.0f);
                    createSurrender();
                }

                break;

            default:
                break;
        }
    } else if (GetCurrentPlayResultStatus() == dWmLib::PLAY_RESULT_UNK_FAILED) {
        mCutsceneId = dCsSeqMng_c::SMC_DEMO_CASTLE_FAIL;
    }

    if (mCutsceneId >= 0) {
        csSeqMng->OrderDemo(mCutsceneId, this, wmPlayer, dCsSeqMng_c::PRIORITY_HIGH);
    }

    if (!dWmLib::isSpecialWorld() && dWmLib::isKoopaShipOnCurrentWorld()) {
        mVec3_c koopaShipPos;

        // [TODO: Fill in params for WM_KOOPASHIP (and WM_KOOPAJR if applicable)]
        if (mCutsceneId == dCsSeqMng_c::SMC_DEMO_W1_CASTLE_CLR || mCutsceneId == dCsSeqMng_c::SMC_DEMO_W3_CASTLE_CLR) {
            dWmActor_c::construct(fProf::WM_KOOPASHIP, this, 2, &koopaShipPos, nullptr);
            if (mCutsceneId == dCsSeqMng_c::SMC_DEMO_W3_CASTLE_CLR) {
                mVec3_c koopaJrPos = mPos;
                koopaJrPos.z -= 100.0f;
                dWmActor_c::construct(fProf::WM_KOOPAJR, this, 0, &koopaJrPos, nullptr);
            }
        }

        if (!IsCourseClear()) {
            koopaShipPos = mVec3_c::Zero;
            dWmActor_c::construct(fProf::WM_KOOPASHIP, this, 1, &koopaShipPos, nullptr);
        }
    }

    init_exec();
}

void daWmCastle_c::init_exec() {
    mCurrProc = PROC_TYPE_EXEC;
}

void daWmCastle_c::mode_exec() {}

void daWmCastle_c::demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) {
    if (cutsceneCommandId == dWmDemo::CUTSCENE_CMD_NONE) {
        return;
    }

    if (!isStaff()) {
        mIsCutEnd = true;
        return;
    }

    if (isFirstFrame) {
        switch (cutsceneCommandId) {

            case dWmDemo::CUTSCENE_CMD_95:
                if (GetClearStatus() == dWmLib::CLEAR_STATUS_SUPER_GUIDE) {
                    if (
                        GetCurrentPlayResultStatus() == dWmLib::PLAY_RESULT_COMPLETED_NORMAL_FIRST_SUPER_GUIDE ||
                        GetCurrentPlayResultStatus() == dWmLib::PLAY_RESULT_COMPLETED_ALREADY_CLEARED_SUPER_GUIDE
                    ) {
                        mIsOpen = false;
                        mModel.removeAnm(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
                        mModel.setAnm(mChrAnim[cobCastleClose]);
                        mChrAnim[cobCastleClose].setFrame(0.0f);
                        mChrAnim[cobCastleClose].setRate(1.0f);
                        dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_CLOSE, mPos, 1);
                    } else {
                        setCutEnd();
                    }
                } else {
                    setCutEnd();
                }

                break;

            case dWmDemo::CUTSCENE_CMD_17:
                if (fManager_c::searchBaseByProfName(fProf::WM_KOOPASHIP, nullptr) == nullptr) {
                    mCutsceneTimer = 60;
                } else {
                    mCutsceneTimer = 1;
                }

                break;

            case dWmDemo::CUTSCENE_CMD_19:
                if (!mIsOpen) {
                    mModel.removeAnm(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
                    mModel.setAnm(mChrAnim[cobCastleOpen]);
                    mChrAnim[cobCastleOpen].setFrame(0.0f);
                    mChrAnim[cobCastleOpen].setRate(2.4f);
                    dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_OPEN, mPos, 1);
                }

                break;

            case dWmDemo::CUTSCENE_CMD_20:
                mModel.removeAnm(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
                mModel.setAnm(mChrAnim[cobCastleClose]);
                mChrAnim[cobCastleClose].setFrame(0.0f);
                mChrAnim[cobCastleClose].setRate(1.0f);
                dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_CLOSE, mPos, 1);
                break;

            case dWmDemo::CUTSCENE_CMD_18:
                mModel.removeAnm(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
                mModel.setAnm(mChrAnim[cobCastleOut]);
                mChrAnim[cobCastleOut].setFrame(0.0f);
                mChrAnim[cobCastleOut].setRate(1.0f);
                dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_OPEN_STRONG, mPos, 1);
                break;

            default:
                break;
        }
    }

    switch (cutsceneCommandId) {
        case dWmDemo::CUTSCENE_CMD_17:
            if (mCutsceneTimer == 1) {
                if (!mIsOpen) {
                    mModel.removeAnm(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
                    mModel.setAnm(mChrAnim[cobCastleOpen]);
                    mChrAnim[cobCastleOpen].setFrame(0.0f);
                    mChrAnim[cobCastleOpen].setRate(2.4f);
                    dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_OBJ_CS_DOOR_OPEN, mPos, 1);
                }

                mCutsceneTimer--;
            } else if (mCutsceneTimer > 0) {
                mCutsceneTimer--;
            } else {
                if (mChrAnim[cobCastleOpen].isStop() || mIsOpen) {
                    mIsOpen = true;
                    mIsCutEnd = true;
                }
            }

            break;

        case dWmDemo::CUTSCENE_CMD_19:
            if (mChrAnim[cobCastleOpen].isStop() || mIsOpen) {
                mIsOpen = true;
                mIsCutEnd = true;
            }

            break;

        case dWmDemo::CUTSCENE_CMD_20:
            if (mChrAnim[cobCastleClose].isStop()) {
                mIsOpen = false;
                mIsCutEnd = true;
            }

            break;

        case dWmDemo::CUTSCENE_CMD_18:
            mIsOpen = true;
            mIsCutEnd = true;
            break;

        default:
            mIsCutEnd = true;
            break;
    }
}

void daWmCastle_c::createSurrender() {
    if (!mHasSurrender) {
        mHasSurrender = true;
        getSurrenderPos(mSurrenderPos);
        dWmActor_c::construct(fProf::WM_SURRENDER, this, mParam, &mSurrenderPos, nullptr);
    }
}

void daWmCastle_c::startShake(float rate, float frame) {
    daWmCastle_c *castle = (daWmCastle_c *) fManager_c::searchBaseByProfName(fProf::WM_CASTLE, nullptr);
    if (castle != nullptr) {
        castle->_startShake(rate, frame);
    }
}

void daWmCastle_c::_startShake(float rate, float frame) {
    if (mChrAnim[cobCastleShake].isStop() || mChrAnim[cobCastleShake].getRate() == 0.0f) {
        mModel.removeAnm(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
        mModel.setAnm(mChrAnim[cobCastleShake]);
        mChrAnim[cobCastleShake].setRate(rate);
        mChrAnim[cobCastleShake].setFrame(frame);
        dWmSeManager_c::m_pInstance->sound(dWmSeManager_c::WM_SE_BOSS_CS_INTO_SHIRO, mPos, 1);
        dWmEffectManager_c::getInstance()->createEffect(dWmEffectManager_c::WM_EFFECT_EVENT_SMOKE, &mModel, "cobCastle", nullptr, nullptr);
    }
}

int daWmCastle_c::getSurrenderPos(mVec3_c &surrenderPos) {
    surrenderPos = dWmLib::getModelNodePos(&mModel, "Koopa");
    return 1;
}

mVec3_c daWmCastle_c::getUnkPos() {
    return mPos + GLOBAL_DATA.mOffset;
}
