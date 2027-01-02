#include <game/common/d_WipeCircle.hpp>
#include <game/common/d_actor/d_a_player_manager.hpp>
#include <game/common/d_actor/d_a_player_demo_manager.hpp>
#include <game/bases/d_fukidashiManager.hpp>
#include <game/common/d_game_common.hpp>
#include <game/bases/d_s_stage.hpp>

dWipeCircle_c *dWipeCircle_c::m_instance;

dWipeCircle_c::dWipeCircle_c(nw4r::ut::Color color, mFaderBase_c::EStatus status) :
    mFaderBase_c(mColor(color), status) {
    m_instance = this;
    mIsCreated = false;
}

dWipeCircle_c::~dWipeCircle_c() {
    m_instance = nullptr;
}

bool dWipeCircle_c::createLayout() {
    static const char *AnmNameTbl[ANIM_NAME_COUNT] = {
        "wipeCircle_00_inWindow.brlan",
        "wipeCircle_00_outWindow.brlan"
    };

    static const char *GROUP_NAME_DT[ANIM_COUNT] = {
        "A00_inWindow",
        "B00_outWindow"
    };
    static const int ANIME_INDEX_TBL[ANIM_COUNT] = {
        inWindow,
        outWindow
    };

    static const char *WPANE_NAME_DT[W_COUNT] = {
        "W_circle_00"
    };

    if (mIsCreated) {
        return true;
    }

    if (!mLyt.ReadResource("wipeCircle/wipeCircle.arc", false)) {
        return false;
    }

    mLyt.build("wipeCircle_00.brlyt", nullptr);
    mLyt.AnimeResRegister(AnmNameTbl, ANIM_NAME_COUNT);
    mLyt.GroupRegister(GROUP_NAME_DT, ANIME_INDEX_TBL, ANIM_COUNT);
    mpRootPane = mLyt.getRootPane();
    mLyt.WPaneRegister(WPANE_NAME_DT, mpWnd, W_COUNT);

    mCenterPos.x = 0.0f;
    mCenterPos.y = 0.0f;
    mIsCreated = true;
    mHasTarget = false;
    mUseCenterPos = false;

    mLyt.AllAnimeEndSetup();

    mpRootPane->SetVisible(false);
    mLyt.mDrawOrder = m2d::DRAW_ORDER_WIPE;
    mAction = IDLE;

    return true;
}

typedef void (dWipeCircle_c::*Proc)();

int dWipeCircle_c::calc() {
    static const Proc Proc_tbl[ACTION_COUNT] = {
        &dWipeCircle_c::OpenSetup,
        &dWipeCircle_c::AnimeEndCheck,
        &dWipeCircle_c::CloseSetup
    };

    if (!mIsCreated) {
        return 1;
    }

    if (mAction != IDLE) {
        (this->*Proc_tbl[mAction])();
        mLyt.AnimePlay();
        mLyt.calc();
    }
    return 1;
}

void dWipeCircle_c::draw() {
    if (mIsCreated) {
        mLyt.entry();
    }
}

// [Fakematch]
#pragma push
#pragma ppc_iro_level 2

void dWipeCircle_c::CenterPosSet() {
    mVec2_c centerPos(0.0f, 0.0f);
    mpRootPane->SetTranslate(mVec3_c(0.0f, 0.0f, 0.0f));
    if (!mHasTarget) {
        return;
    }

    mHasTarget = false;
    if (mUseCenterPos) {
        mUseCenterPos = false;
        centerPos.x = mCenterPos.x;
        centerPos.y = mCenterPos.y;
    } else {
        int targetPlayerNo = daPyDemoMng_c::mspInstance->mPlayerNo;
        if (dScStage_c::m_KoopaJrEscape) {
            targetPlayerNo = 0;
        }
        if (targetPlayerNo < 0) {
            return;
        }

        dAcPy_c *targetPlayer = daPyMng_c::getPlayer(targetPlayerNo);
        if (targetPlayer == nullptr) {
            return;
        }

        static float PLAYER_OFFSET_Y_DATA_TBL[PLAYER_COUNT][POWERUP_COUNT] = {
            {
                dfukidashiInfo_c::c_MARIO_NORMAL_OFFSET_Y,
                dfukidashiInfo_c::c_MARIO_SUPER_OFFSET_Y,
                dfukidashiInfo_c::c_MARIO_FIRE_OFFSET_Y,
                dfukidashiInfo_c::c_MARIO_MAME_OFFSET_Y,
                dfukidashiInfo_c::c_MARIO_PROPEL_OFFSET_Y,
                dfukidashiInfo_c::c_MARIO_PENGUIN_OFFSET_Y,
                dfukidashiInfo_c::c_MARIO_ICE_OFFSET_Y,
            },
            {
                dfukidashiInfo_c::c_LUIGI_NORMAL_OFFSET_Y,
                dfukidashiInfo_c::c_LUIGI_SUPER_OFFSET_Y,
                dfukidashiInfo_c::c_LUIGI_FIRE_OFFSET_Y,
                dfukidashiInfo_c::c_LUIGI_MAME_OFFSET_Y,
                dfukidashiInfo_c::c_LUIGI_PROPEL_OFFSET_Y,
                dfukidashiInfo_c::c_LUIGI_PENGUIN_OFFSET_Y,
                dfukidashiInfo_c::c_LUIGI_ICE_OFFSET_Y,
            },
            {
                dfukidashiInfo_c::c_KINOPIO_NORMAL_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_SUPER_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_FIRE_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_MAME_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_PROPEL_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_PENGUIN_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_ICE_OFFSET_Y,
            },
            {
                dfukidashiInfo_c::c_KINOPIO_NORMAL_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_SUPER_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_FIRE_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_MAME_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_PROPEL_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_PENGUIN_OFFSET_Y,
                dfukidashiInfo_c::c_KINOPIO_ICE_OFFSET_Y,
            }
        };
        daPyLabel::Type_e targetPlayerType = daPyMng_c::getPlayerType(targetPlayerNo);
        daPyLabel::Mode_e targetPlayerMode = daPyMng_c::getPlayerMode(targetPlayerType);

        mVec3_c targetPos;
        targetPos.x = targetPlayer->mPos.x;
        float offs = PLAYER_OFFSET_Y_DATA_TBL[targetPlayerType][targetPlayerMode];
        targetPos.y = targetPlayer->mPos.y + offs * 0.5f;
        targetPos.z = targetPlayer->mPos.z;
        dGameCom::getGlbPosToLyt(targetPos);
        centerPos.x = targetPos.x;
        centerPos.y = targetPos.y;
    }

    mpRootPane->SetTranslate(mVec3_c(centerPos, 0.0f));
}

#pragma pop

void dWipeCircle_c::OpenSetup() {
    mLyt.AllAnimeEndSetup();
    mLyt.AnimeStartSetup(outWindow, false);
    mAction = ANIME_END_CHECK;
    CenterPosSet();
}

void dWipeCircle_c::AnimeEndCheck() {
    if (!mLyt.isAnime(-1)) {
        if (getStatus() == FADE_IN) {
            mStatus = HIDDEN;
            mFlag |= FADE_IN_COMPLETE;
            mpRootPane->SetVisible(false);
        } else {
            mStatus = OPAQUE;
            mFlag |= FADE_OUT_COMPLETE;
        }
        mCenterPos.x = 0.0f;
        mCenterPos.y = 0.0f;
        mAction = IDLE;
    }
}

void dWipeCircle_c::CloseSetup() {
    mLyt.AllAnimeEndSetup();
    mLyt.AnimeStartSetup(inWindow, false);
    mAction = ANIME_END_CHECK;
    CenterPosSet();
}

void dWipeCircle_c::setStatus(mFaderBase_c::EStatus status) {
    if (status == OPAQUE) {
        mStatus = OPAQUE;
        mpWnd[W_circle_00]->SetAlpha(255);
        mLyt.ReverseAnimeStartSetup(outWindow, false);
        mpRootPane->SetVisible(true);
        mLyt.AnimePlay();
        mLyt.calc();
    } else if (status == HIDDEN) {
        mStatus = HIDDEN;
        mpWnd[W_circle_00]->SetAlpha(0);
        mLyt.ReverseAnimeStartSetup(inWindow, false);
        mpRootPane->SetVisible(true);
        mLyt.AnimePlay();
        mLyt.calc();
    }
}

bool dWipeCircle_c::fadeIn() {
    bool res = mFaderBase_c::fadeIn();
    if (res) {
        mAction = OPEN_SETUP;
    }
    return res;
}

bool dWipeCircle_c::fadeOut() {
    bool res = mFaderBase_c::fadeOut();
    if (res) {
        mAction = CLOSE_SETUP;
    }
    return res;
}
