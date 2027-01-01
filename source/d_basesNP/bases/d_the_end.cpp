#include <game/bases/d_the_end.hpp>
#include <game/SFramework/f_profile.hpp>
#include <game/SFramework/f_profile_name.hpp>
#include <game/bases/d_WarningManager.hpp>
#include <constants/message_list.h>

STATE_DEFINE(dTheEnd_c, OnStageWait);
STATE_DEFINE(dTheEnd_c, OnStageAnimeEndWait);
STATE_DEFINE(dTheEnd_c, NowDisp);
STATE_DEFINE(dTheEnd_c, ExitAnimeEndWait);

BASE_PROFILE(THE_END, dTheEnd_c);

dTheEnd_c::dTheEnd_c() : mStateMgr(*this, StateID_OnStageWait), mIsCreated(false) {}

dTheEnd_c::~dTheEnd_c() {}

int dTheEnd_c::create() {
    if (mIsCreated) {
        return SUCCEEDED;
    }

    if (!createLayout()) {
        return NOT_READY;
    }

    mIsCreated = true;
    mIsOpen = false;
    mIsExit = false;
    mLayout.mDrawOrder = m2d::DRAW_ORDER_THE_END;
    mpRootPane->SetVisible(false);
    return SUCCEEDED;
}

bool dTheEnd_c::createLayout() {
    static const char *AnmNameTbl[ANIM_COUNT] = {
        "TheEnd_00_inDraw.brlan",
        "TheEnd_00_outDraw.brlan"
    };

    static const char *GROUP_NAME_DT[ANIM_COUNT] = {
        "A00_draw", "A00_draw"
    };

    static const int ANIME_INDEX_TBL[ANIM_COUNT] = {
        ANIM_IN_DRAW, ANIM_OUT_DRAW
    };

    static const char *T_PANE_FIXED_NAME_TBL[] = {
        "T_TheEnd_00",
    };

    static const int MESSAGE_DATA_TBL[ARRAY_SIZE(T_PANE_FIXED_NAME_TBL)] = {
        MSG_THE_END,
    };

    bool res = mLayout.ReadResource("TheEnd/TheEnd.arc", false);
    if (!res) {
        return false;
    }

    mLayout.build("TheEnd_00.brlyt", nullptr);
    mLayout.AnimeResRegister(AnmNameTbl, ARRAY_SIZE(AnmNameTbl));
    mLayout.GroupRegister(GROUP_NAME_DT, ANIME_INDEX_TBL, ARRAY_SIZE(GROUP_NAME_DT));
    mpRootPane = mLayout.getRootPane();

    dMessage_c::getMesRes();
    mLayout.TPaneNameRegister(T_PANE_FIXED_NAME_TBL, MESSAGE_DATA_TBL, BMG_CATEGORY_THE_END, ARRAY_SIZE(T_PANE_FIXED_NAME_TBL));
    return true;
}

int dTheEnd_c::preExecute() {
    if (dBase_c::preExecute() == NOT_READY) {
        return NOT_READY;
    }

    return !dWarningManager_c::getInstance()->isWarning();
}

int dTheEnd_c::execute() {
    if (mIsCreated) {
        mStateMgr.executeState();
        mLayout.AnimePlay();
        mLayout.calc();
    }

    return SUCCEEDED;
}

int dTheEnd_c::draw() {
    if (mIsCreated) {
        mLayout.entry();
    }

    return SUCCEEDED;
}

int dTheEnd_c::doDelete() {
    return mLayout.doDelete();
}

void dTheEnd_c::initializeState_OnStageWait() {
    mLayout.AllAnimeEndSetup();
    mpRootPane->SetVisible(false);
    mIsAnimating = false;
    mIsOpen = false;
    // [Bug: mIsExit is never reset]
}

void dTheEnd_c::executeState_OnStageWait() {
    if (!mIsOpen) {
        return;
    }

    mStateMgr.changeState(StateID_OnStageAnimeEndWait);
}

void dTheEnd_c::finalizeState_OnStageWait() {}

void dTheEnd_c::initializeState_OnStageAnimeEndWait() {
    mLayout.AnimeStartSetup(ANIM_IN_DRAW, false);
    mpRootPane->SetVisible(true);
    mIsAnimating = true;
}

void dTheEnd_c::executeState_OnStageAnimeEndWait() {
    if (!mLayout.isAnime(-1)) {
        mStateMgr.changeState(StateID_NowDisp);
    }
}

void dTheEnd_c::finalizeState_OnStageAnimeEndWait() {
    mIsAnimating = false;
}

void dTheEnd_c::initializeState_NowDisp() {}

void dTheEnd_c::executeState_NowDisp() {
    if (!mIsExit) {
        return;
    }

    mStateMgr.changeState(StateID_ExitAnimeEndWait);
}

void dTheEnd_c::finalizeState_NowDisp() {}

void dTheEnd_c::initializeState_ExitAnimeEndWait() {
    mLayout.AnimeStartSetup(ANIM_OUT_DRAW, false);
    mIsAnimating = true;
}

void dTheEnd_c::executeState_ExitAnimeEndWait() {
    if (!mLayout.isAnime(-1)) {
        mStateMgr.changeState(StateID_OnStageWait);
    }
}

void dTheEnd_c::finalizeState_ExitAnimeEndWait() {
    mIsAnimating = false;
}
