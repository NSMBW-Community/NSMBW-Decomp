#include <game/bases/d_a_wm_small_cloud.hpp>
#include <game/bases/d_a_wm_map.hpp>
#include <game/bases/d_cs_seq_manager.hpp>
#include <game/bases/d_res_mng.hpp>
#include <game/bases/d_s_world_map_static.hpp>
#include <game/bases/d_wm_lib.hpp>
#include <game/sLib/s_GlobalData.hpp>
#include <MSL/cstdio>

ACTOR_PROFILE(WM_SMALLCLOUD, daWmSmallCloud_c, 0);

template <>
const daWmSmallCloud_c::GlobalData_t sGlobalData_c<daWmSmallCloud_c>::mData = {
    .mBgmParamW6 = { 8, 0 },
    .mBgmParam = { 8, 0 }
};

daWmSmallCloud_c::daWmSmallCloud_c() {}

daWmSmallCloud_c::~daWmSmallCloud_c() {
    if (mpBgmSync != nullptr) {
        delete mpBgmSync;
    }
}

int daWmSmallCloud_c::create() {
    dWmBgmSync_c *bgmSync = new dWmBgmSync_c();
    mpBgmSync = bgmSync;

    if (dScWMap_c::m_WorldNo == WORLD_6) {
        bgmSync->initialize(&GLOBAL_DATA.mBgmParamW6);
    } else {
        bgmSync->initialize(&GLOBAL_DATA.mBgmParam);
    }

    createModel();
    mClipSphere.set(mPos, 400.0f);

    calcModel();
    initState();
    return SUCCEEDED;
}

int daWmSmallCloud_c::execute() {
    mpBgmSync->execute();
    if (mpBgmSync->mTriggered) {
        float rate = mpBgmSync->getAnmRate(mChrAnim[MOVE].mFrameMax);
        mChrAnim[MOVE].setRate(rate);
    }

    static const ProcFunc Proc_tbl[PROC_COUNT] = {
        &daWmSmallCloud_c::mode_exec
    };

    dCsSeqMng_c *csSeqMng = dCsSeqMng_c::ms_instance;
    if (csSeqMng->FUN_80915600()) {
        processCutsceneCommand(csSeqMng->GetCutName(), csSeqMng->m_164);
    } else {
        (this->*Proc_tbl[mCurrProc])();
    }

    calcNodePos();
    mModel.play();
    calcModel();

    return SUCCEEDED;
}

int daWmSmallCloud_c::draw() {
    mModel.entry();
    return SUCCEEDED;
}

int daWmSmallCloud_c::doDelete() {
    return SUCCEEDED;
}

void daWmSmallCloud_c::createModel() {
    mAllocator.createFrmHeap(-1, mHeap::g_gameHeaps[mHeap::GAME_HEAP_DEFAULT], nullptr, 0x20);

    char buffer[10];
    sprintf(buffer, "CS_W%d", dScWMap_c::m_WorldNo + 1);
    mResFile = dResMng_c::m_instance->getRes(buffer, "g3d/model.brres");

    static const char *scResMdlNames[MODEL_TYPE_COUNT] = {
        "CS_W7_MoveCloud01",
        "CS_W7_MoveCloud02",
        "CS_W7_MoveCloud03",
        "CS_W6aCloud"
    };

    nw4r::g3d::ResMdl resMdl = mResFile.GetResMdl(scResMdlNames[GetCloudType()]);
    mModel.create(resMdl, &mAllocator, nw4r::g3d::ScnMdl::BUFFER_RESMATMISC, 1);

    static const m3d::playMode_e scPlayModes[ANIM_COUNT] = {
        m3d::FORWARD_LOOP
    };

    for (int i = 0; i < ANIM_COUNT; i++) {
        static const char *scResAnmNames[MODEL_TYPE_COUNT] = {
            scResMdlNames[0],
            scResMdlNames[1],
            scResMdlNames[2],
            scResMdlNames[3]
        };

        nw4r::g3d::ResAnmChr resAnmChr = mResFile.GetResAnmChr(scResAnmNames[GetCloudType()]);
        mChrAnim[i].create(resMdl, resAnmChr, &mAllocator, nullptr);
        mChrAnim[i].mPlayMode = scPlayModes[i];
        mChrAnim[i].setRate(0.0f);
        mChrAnim[i].setFrame(0.0f);
        mModel.setAnm(mChrAnim[MOVE]); // [Bug? Should probably be mChrAnim[i]]
    }

    dWmActor_c::setSoftLight_Map(mModel);
    mAllocator.adjustFrmHeap();
}

void daWmSmallCloud_c::calcModel() {
    mVec3_c pos = mPos;
    mAng3_c angle = mAngle;
    mMatrix.trans(pos);
    mMatrix.ZXYrotM(angle);
    mModel.setLocalMtx(&mMatrix);
    mModel.setScale(mScale);
    mModel.calc(false);
}

void daWmSmallCloud_c::initState() {
    mChrAnim[MOVE].setRate(1.0f);
    mChrAnim[MOVE].setFrame(0.0f);

    calcNodePos();
    init_exec();

    if (GetCloudType() == W6_Cloud) {
        mModel.setPriorityDraw(0, 0);
        if (dWmLib::IsCourseClear(WORLD_6, STAGE_CASTLE)) {
            mVisible = true;
        } else {
            mVisible = false;
        }
    }
}

void daWmSmallCloud_c::init_exec() {
    mCurrProc = PROC_TYPE_EXEC;
}

void daWmSmallCloud_c::mode_exec() {}

void daWmSmallCloud_c::processCutsceneCommand(int cutsceneCommandId, bool isFirstFrame) {
    if (cutsceneCommandId != dCsSeqMng_c::CUTSCENE_CMD_NONE && !isStaff()) {
        mIsCutEnd = true;
    }
}

void daWmSmallCloud_c::calcNodePos() {
    static const char *scNodeNames[MODEL_TYPE_COUNT] = {
        "MoveCloud01",
        "MoveCloud02",
        "MoveCloud03",
        "CloudLarge"
    };

    daWmMap_c::m_instance->GetNodePos(scNodeNames[GetCloudType()], mPos);
}
