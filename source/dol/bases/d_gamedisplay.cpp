#include <game/bases/d_gamedisplay.hpp>
#include <game/SFramework/f_profile_name.hpp>
#include <game/common/d_actor/d_a_player_manager.hpp>
#include <game/common/d_actor/d_actorcreate_manager.hpp>
#include <game/common/d_game_com.hpp>
#include <game/common/d_info.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/common/d_save_mng.hpp>
#include <game/bases/d_s_world_map.hpp>
#include <game/common/d_stage_timer.hpp>
#include <game/common/d_pause_manager.hpp>
#include <constants/sound_list.h>
#include <game/snd/snd_audio_mgr.hpp>
#include <game/common/d_multi_manager.hpp>
#include <game/SMachine/m_fader.hpp>

ACTOR_PROFILE(GAMEDISPLAY, dGameDisplay_c, 0);

STATE_DEFINE(dGameDisplay_c, ProcMainGame);
STATE_DEFINE(dGameDisplay_c, ProcMainPause);
STATE_DEFINE(dGameDisplay_c, ProcGoalSettleUp);
STATE_DEFINE(dGameDisplay_c, ProcGoalEnd);

dGameDisplay_c *dGameDisplay_c::m_instance;

const int dGameDisplay_c::c_PLAYNUM_DIGIT = 2;
const int dGameDisplay_c::c_COINNUM_DIGIT = 2;
const int dGameDisplay_c::c_TIME_DIGIT = 3;
const int dGameDisplay_c::c_SCORE_DIGIT = 8;

dGameDisplay_c::dGameDisplay_c() :
    mStateMgr(*this, StateID_ProcMainGame),
    m_452(true),
    mHasLoadedLayout(false) {
    m_instance = this;
}

dGameDisplay_c::~dGameDisplay_c() {
    m_instance = nullptr;
}

int dGameDisplay_c::create() {
    if (mHasLoadedLayout) {
        return 1;
    }

    if (!createLayout()) {
        return 0;
    }

    mLayout.mDrawOrder = m2d::DRAW_ORDER_GAME_DISPLAY;

    for (int i = 0; i < PLAYER_COUNT; i++) {
        mPrevRemLives[i] = -1;
        m1UpEffectCooldown[i] = 0;
        mIsGray[i] = false;
    }

    mPrevScore = 1;
    m_3e4 = 1;
    mPrevCoins = 1;
    mPrevTime = -1;
    mScoreUpdateTimer = 2;

    setPlayNum(mPrevRemLives);
    setCoinNum(0);
    setTime(0);
    setScore(0);

    m_438 = 0;
    m_440 = 0;
    m_3fc = -1;
    m_3f8 = -1;
    m_444 = 0;
    m_453 = false;
    mTimer = 0;
    m_404 = 30;
    m_408 = 30;
    m_40c = 0;
    m_43c = 0;
    m_540 = 0;
    m_53c = 0;
    m_538 = 0;

    RestDispSetup();
    AlphaLaybySetup();
    mLayout.AllAnimeEndSetup();

    if (
        dScStage_c::m_gameMode == dInfo_c::GAME_MODE_TITLE ||
        dScStage_c::m_gameMode == dInfo_c::GAME_MODE_TITLE_REPLAY ||
        dScStage_c::m_miniGame ||
        dInfo_c::m_startGameInfo.mLevel1 == STAGE_PEACH_CASTLE ||
        dScStage_c::m_isStaffCredit
    ) {
        mpRootPane->SetVisible(false);
    } else {
        mpRootPane->SetVisible(true);
    }

    if (dScStage_c::m_gameMode == dInfo_c::GAME_MODE_SUPER_GUIDE) {
        mpNullPanes[N_otasukeInfo_00]->SetVisible(true);
    } else {
        mpNullPanes[N_otasukeInfo_00]->SetVisible(false);
    }

    if (PauseManager_c::m_OtasukeAfter) {
        mIsOtasuke = true;
        mpNullPanes[N_otasukeChu_00]->SetVisible(true);
        mpNullPanes[N_left_00]->SetVisible(false);
        mLayout.ReverseAnimeStartSetup(0, false);
    } else {
        mIsOtasuke = false;
        mpNullPanes[N_otasukeChu_00]->SetVisible(false);
        mpNullPanes[N_left_00]->SetVisible(true);
    }

    if (dInfo_c::m_startGameInfo.mLevel1 == STAGE_CANNON) {
        mpNullPanes[N_collection_00]->SetVisible(false);
        mpNullPanes[N_score_00]->SetVisible(false);
        mpNullPanes[N_time_00]->SetVisible(false);
    } else {
        mpNullPanes[N_collection_00]->SetVisible(true);
        mpNullPanes[N_score_00]->SetVisible(true);
        mpNullPanes[N_time_00]->SetVisible(true);
    }

    if (dInfo_c::mGameFlag & dInfo_c::GAME_FLAG_IS_COIN_BATTLE) {
        mpNullPanes[N_score_00]->SetVisible(false);
    }


    dMj2dGame_c *save = dSaveMng_c::m_instance->getSaveGame(-1);
    u32 w = dInfo_c::m_startGameInfo.mWorld1;
    u32 l = dInfo_c::m_startGameInfo.mLevel1;
    if (w > WORLD_USED_COUNT) {
        w = 0;
    }
    if (l > STAGE_STAFFROLL) {
        l = STAGE_1;
    }

    if (
        !(dInfo_c::mGameFlag & dInfo_c::GAME_FLAG_MULTIPLAYER_MODE) &&
        !(dInfo_c::mGameFlag & dInfo_c::GAME_FLAG_31) &&
        !dScWMap_c::IsCourseType(w, l, dScWMap_c::COURSE_TYPE_NO_STAR_COINS)
    ) {
        mpNullPanes[N_collection_00]->SetVisible(false);
    }

    for (uint i = 0; i < STAR_COIN_COUNT; i++) {
        m_3ec[i] = 3;
        if (dScStage_c::mCollectionCoin[i] != daPyLabel::TYPE_COUNT || save->isCollectCoin(w, l, i)) {
            mpPicturePanes[P_collectOff_00 + 2 * i]->SetVisible(false);
            mpPicturePanes[P_collection_00 + 2 * i]->SetVisible(true);
            m_3ec[i] = 2;
        }
    }

    mVec2_c disp_scale;
    dGameCom::DispSizeScale(disp_scale);
    mpNullPanes[N_proportionL_00]->SetScale(disp_scale);
    mpNullPanes[N_proportionR_00]->SetScale(disp_scale);

    mOffsetProportionL = mpNullPanes[N_proportionL_00]->GetTranslate();
    mOffsetProportionR = mpNullPanes[N_proportionR_00]->GetTranslate();
    mOffsetOtasukeChu = mpNullPanes[N_otasukeChu_00]->GetTranslate();
    mOffsetAreaZanki = mpNullPanes[N_areaZanki_00]->GetTranslate();
    mOffsetOtasukeInfo = mpNullPanes[N_otasukeInfo_00]->GetTranslate();
    mOffsetAreaCoin = mpNullPanes[N_areaCoin_00]->GetTranslate();
    mOffsetAreaScore = mpNullPanes[N_areaScore_00]->GetTranslate();
    mOffsetTime = mpNullPanes[N_time_00]->GetTranslate();

    OtehonPosChange();

    m_449 = false;
    m_44a = false;
    mHasLoadedLayout = true;
    m_44c = false;
    for (int i = 0; i < LAYBY_AREA_COUNT; i++) {
        mAreaAlpha[i] = 255;
        mLaybyAreaActive[i] = false;
    }
    m_450 = false;
    m_451 = false;

    mLayout.calc();

    return SUCCEEDED;
}

int dGameDisplay_c::execute() {
    if (mHasLoadedLayout) {
        RestCoinAnimeCheck();
        mStateMgr.executeState();

        if (mLayout.isAllAnime() || m_450 || m_451) {
            mLayout.AnimePlay();
            mLayout.calc();
        }

        AreaCheck();
        AlphaEnterAndExit();

        for (int i = 0; i < PLAYER_COUNT; i++) {
            if (m1UpEffectCooldown[i]) {
                m1UpEffectCooldown[i]--;
            }
        }
    }

    return SUCCEEDED;
}

int dGameDisplay_c::draw() {
    if (!m_452) {
        return SUCCEEDED;
    }

    if (mHasLoadedLayout) {
        mLayout.entry();
    }

    return SUCCEEDED;
}

int dGameDisplay_c::doDelete() {
    return mLayout.doDelete();
}

void dGameDisplay_c::OtehonPosChange() {
    if (dScStage_c::m_gameMode != dInfo_c::GAME_MODE_HINT_MOVIE) {
        return;
    }

    mVec3_c v;
    v.set(0.0f, 0.0f, 0.0f);
    v.x += 16.0f;
    v += mOffsetProportionL;
    mpNullPanes[N_proportionL_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.x -= 16.0f;
    v += mOffsetProportionR;
    mpNullPanes[N_proportionR_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.y -= 23.0f;
    v += mOffsetOtasukeChu;
    mpNullPanes[N_otasukeChu_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.y -= 23.0f;
    v += mOffsetAreaZanki;
    mpNullPanes[N_areaZanki_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.y += 23.0f;
    v += mOffsetOtasukeInfo;
    mpNullPanes[N_otasukeInfo_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.y -= 23.0f;
    v += mOffsetAreaCoin;
    mpNullPanes[N_areaCoin_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.y -= 23.0f;
    v += mOffsetAreaScore;
    mpNullPanes[N_areaScore_00]->SetTranslate(v);

    v.set(0.0f, 0.0f, 0.0f);
    v.y -= 23.0f;
    v += mOffsetTime;
    mpNullPanes[N_time_00]->SetTranslate(v);

    mLayout.calc();
}

void dGameDisplay_c::AreaSetup(int a, int areaPane) {
    nw4r::math::MTX34 mtx = mpNullPanes[areaPane]->GetGlobalMtx();
    mLaybyAreas[a].mLeft = mtx._03;
    mLaybyAreas[a].mRight = mtx._03;
    mLaybyAreas[a].mTop = mtx._13;
    mLaybyAreas[a].mBottom = mtx._13;
    nw4r::lyt::Size size = mpNullPanes[areaPane]->GetSize();

    float w = size.width;
    switch (mpNullPanes[areaPane]->GetBasePositionH()) {
        case 0:
            mLaybyAreas[a].mRight += w;
            break;
        case 1:
            w /= 2;
            mLaybyAreas[a].mLeft -= w;
            mLaybyAreas[a].mRight += w;
            break;
        case 2:
            mLaybyAreas[a].mLeft -= w;
            break;
    }

    float h = size.height;
    switch (mpNullPanes[areaPane]->GetBasePositionV()) {
        case 0:
            mLaybyAreas[a].mBottom -= h;
            break;
        case 1:
            h /= 2;
            mLaybyAreas[a].mTop += h;
            mLaybyAreas[a].mBottom -= h;
            break;
        case 2:
            mLaybyAreas[a].mTop += h;
            break;
    }
}


void dGameDisplay_c::AlphaLaybySetup() {
    for (int i = 0; i < LAYBY_AREA_COUNT; i++) {
        AreaSetup(i, N_areaZanki_00 + i);
    }

    if (m_414 != P_marioIcon_00) {
        nw4r::lyt::Pane *pane = mpPicturePanes[m_414];
        nw4r::math::MTX34 mtx = pane->GetGlobalMtx();
        nw4r::lyt::Size size = pane->GetSize();

        float f = mtx._03 + size.width * 0.5f;
        f += 60.0f;
        mLaybyAreas[0].mRight = f;
    }
}


void dGameDisplay_c::RestDispSetup() {
    mVec3_c iconPos[4];

    static const u32 P_PANE_TBL[PLAYER_COUNT] = {
        P_marioIcon_00,
        P_luijiIcon_00,
        P_kinoY_00,
        P_kinoB_00,
    };

    iconPos[daPyLabel::MARIO] = mpPicturePanes[P_marioIcon_00]->GetTranslate();
    mpPicturePanes[P_marioIcon_00]->SetVisible(false);
    iconPos[daPyLabel::LUIGI] = mpPicturePanes[P_luijiIcon_00]->GetTranslate();
    mpPicturePanes[P_luijiIcon_00]->SetVisible(false);
    iconPos[daPyLabel::YELLOW_TOAD] = mpPicturePanes[P_kinoB_00]->GetTranslate();
    mpPicturePanes[P_kinoB_00]->SetVisible(false);
    iconPos[daPyLabel::BLUE_TOAD] = mpPicturePanes[P_kinoY_00]->GetTranslate();
    mpPicturePanes[P_kinoY_00]->SetVisible(false);

    int iconPosIdx = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        int idx = daPyMng_c::getPlayerNo(daPyLabel::scTypeBaseTable[i]);
        if (!daPyMng_c::getPlayerEntry(idx)) {
            continue;
        }

        mpPicturePanes[P_PANE_TBL[i]]->SetVisible(true);
        mpPicturePanes[P_PANE_TBL[i]]->SetTranslate(iconPos[iconPosIdx]);
        iconPosIdx++;
        m_414 = P_marioIcon_00 + i;
    }
}

bool dGameDisplay_c::createLayout() {
    static const char *AnmNameTbl[] = {
        "gameScene_37_inMarioCoin.brlan"
    };

    static const char *GROUP_NAME_DT[] = {
        "C00_inMarioCoin"
    };
    static const int ANIME_INDEX_TBL[] = {
        0
    };

    static const char *NPANE_NAME_DT[] = {
        "N_otasukeInfo_00", "N_otasukeChu_00",
        "N_left_00",
        "N_coin_00",
        "N_collection_00",
        "N_score_00",
        "N_areaZanki_00", "N_areaCoin_00", "N_areaScore_00",
        "N_marioIcon_00", "N_luigiIcon_00", "N_kinoB_00", "N_kinoY_00",
        "N_coin_01",
        "N_time_00",
        "N_proportionL_00", "N_proportionR_00",
        "N_coin1st_00", "N_coin2nd_00", "N_coin3rd_00"
    };

    static const char *PPANE_NAME_DT[] = {
        "P_collectOff_00", "P_collection_00",
        "P_collectOff_01", "P_collection_01",
        "P_collectOff_02", "P_collection_02",
        "P_marioIcon_00", "P_luijiIcon_00",
        "P_kinoB_00", "P_kinoY_00"
    };

    static const char *TPANE_NAME_DT[] = {
        "T_left_00", "T_x_01",
        "T_left_01", "T_x_02",
        "T_left_02", "T_x_03",
        "T_left_03", "T_x_04",
        "T_coin_00",
        "T_time_00",
        "T_score_00"
    };

    static const char *T_PANE_NAME_TBL[] = {
        "T_otaChuS_00", "T_otaChu_01",
        "T_InfoS_00", "T_Info_00"
    };

    static const int MESSAGE_DATA_TBL[] = {
        0x14, 0x14, 0x13, 0x13
    };

    if (!mLayout.ReadResource("gameScene/gameScene.arc", false)) {
        return false;
    }

    mLayout.build("gameScene_37.brlyt", nullptr);
    mLayout.AnimeResRegister(AnmNameTbl, 1);
    mLayout.GroupRegister(GROUP_NAME_DT, ANIME_INDEX_TBL, 1);

    mpRootPane = mLayout.getRootPane();
    mLayout.NPaneRegister(NPANE_NAME_DT, mpNullPanes, N_COUNT);
    mLayout.PPaneRegister(PPANE_NAME_DT, mpPicturePanes, P_COUNT);

    mpPicturePanes[P_collectOff_00]->SetVisible(true);
    mpPicturePanes[P_collection_00]->SetVisible(false);
    mpPicturePanes[P_collectOff_01]->SetVisible(false); // [???]
    mpPicturePanes[P_collectOff_01]->SetVisible(true);
    mpPicturePanes[P_collection_01]->SetVisible(false);
    mpPicturePanes[P_collectOff_02]->SetVisible(false); // [???]
    mpPicturePanes[P_collectOff_02]->SetVisible(true);
    mpPicturePanes[P_collection_02]->SetVisible(false);

    mpPicturePanes[P_marioIcon_00]->SetVisible(false);

    mLayout.TPaneRegister(TPANE_NAME_DT, mpTextBoxes, T_COUNT);
    mLayout.TPaneNameRegister(T_PANE_NAME_TBL, MESSAGE_DATA_TBL, 1, 4);

    return true;
}


void dGameDisplay_c::RestCoinAnimeCheck() {
    if (m_44a) {
        m_449 = false;
    }
    if (!m_449) {
        return;
    }

    m_449 = false;
    m_44a = true;
    mLayout.AnimeStartSetup(0, false);

    if (dActorCreateMng_c::m_instance->mIsGoalPoleDemo) {
        PauseManager_c::m_instance->mDisablePause = true;
    }
}


void dGameDisplay_c::AreaCheck() {
    if (!mpRootPane->IsVisible()) {
        return;
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (!daPyMng_c::checkPlayer(i)) {
            continue;
        }

        dAcPy_c *player = daPyMng_c::getPlayer(i);
        if (player == nullptr) {
            continue;
        }

        mVec3_c pos = player->getCenterPos();
        dGameCom::getGlbPosToLyt(pos);

        for (int i = 0; i < LAYBY_AREA_COUNT; i++) {
            if (
                !mLaybyAreaActive[i] &&
                mLaybyAreas[i].mLeft < pos.x &&
                mLaybyAreas[i].mRight > pos.x &&
                mLaybyAreas[i].mTop > pos.y &&
                mLaybyAreas[i].mBottom < pos.y
            ) {
                mLaybyAreaActive[i] = true;
                m_450 = true;
            }
        }
    }
}


void dGameDisplay_c::AlphaEnterAndExit() {
    if (!mpRootPane->IsVisible()) {
        return;
    }

    int x = 0;
    for (int i = 0; i < LAYBY_AREA_COUNT; i++) {
        int a = mpNullPanes[N_areaZanki_00 + i]->GetAlpha();
        if (mLaybyAreaActive[i]) {
            if (a <= 70) {
                x++;
            }
        } else if (a >= 255) {
            x++;
        }
    }

    if (x >= LAYBY_AREA_COUNT) {
        m_450 = false;
    } else {
        m_450 = true;
    }

    int max_alpha = 0xFF;
    int min_alpha = 70;
    int step = 12;

    for (int i = 0; i < LAYBY_AREA_COUNT; i++) {
        int d = step;
        if (mLaybyAreaActive[i]) {
            d *= -1;
        }
        mAreaAlpha[i] += d;
        if (mAreaAlpha[i] <= min_alpha) {
            mAreaAlpha[i] = min_alpha;
        }
        if (mAreaAlpha[i] >= max_alpha) {
            mAreaAlpha[i] = max_alpha;
        }

        mpNullPanes[N_areaZanki_00 + i]->SetAlpha(mAreaAlpha[i]);
        mLaybyAreaActive[i] = false;
    }
}

bool dGameDisplay_c::NormalSettle() {
    dStageTimer_c *timer = dStageTimer_c::m_instance;

    s16 timerVal = timer->convertToIGT();
    bool ret;
    if (timerVal > 0) {
        int score = 0;
        for (int x = m_40c; x > 0; x--) {
            timerVal--;
            score += m_410;
            if (timerVal <= 0) {
                break;
            }
        }

        timer->setTimer(timerVal);

        if (!(dInfo_c::mGameFlag & 0x40)) {
            SndAudioMgr::sInstance->holdSystemSe(SE_SYS_SCORE_COUNT, 1);
        }

        daPyMng_c::addScore(score, -1);
        ret = false;
    } else {
        ret = true;
    }

    return ret;
}

bool dGameDisplay_c::OtasukeSettle() {
    dStageTimer_c *timer = dStageTimer_c::m_instance;
    s16 timerVal = timer->convertToIGT();
    int score = daPyMng_c::getScore();

    if (timerVal == 0 && score == 0 && mPrevCoins == 0) {
        return true;
    }

    if (mPrevCoins != 0) {
        mPrevCoins -= 3;
        if (mPrevCoins < 0) {
            mPrevCoins = 0;
        }
    }

    dGameCom::LayoutDispNumber(mPrevCoins, c_COINNUM_DIGIT, mpTextBoxes[N_areaScore_00], false);

    if (timerVal) {
        timerVal -= m_40c;
        if (timerVal < 0) {
            timerVal = 0;
        }
    }
    timer->setTimer(timerVal);

    if (score) {
        score -= m_410 * m_40c;
        if (score < 0) {
            score = 0;
        }
    }
    daPyMng_c::setScore(score);

    SndAudioMgr::sInstance->holdSystemSe(SE_SYS_SCORE_COUNT, 1);

    return false;
}

// ----------------
// StateID_ProcMainGame
// ----------------

void dGameDisplay_c::initializeState_ProcMainGame() {
    m_43c = 0;
    m_451 = false;
    m_453 = false;
}

void dGameDisplay_c::executeState_ProcMainGame() {
    if (m_438 != 1) {
        if (m_44c) {
            mStateMgr.changeState(StateID_ProcGoalSettleUp);
        }
        return;
    } else {
        m_440 = 0;
        mStateMgr.changeState(StateID_ProcMainPause);
    }
}

void dGameDisplay_c::finalizeState_ProcMainGame() {
    m_451 = true;
}

// ----------------
// StateID_ProcMainPause
// ----------------

void dGameDisplay_c::initializeState_ProcMainPause() {
    m_43c = 1;
    m_438 = 0;
}

void dGameDisplay_c::executeState_ProcMainPause() {
    if (m_440 == 1) {
        mStateMgr.changeState(StateID_ProcMainGame);
    }
}
void dGameDisplay_c::finalizeState_ProcMainPause() {
    m_440 = 0;
}

// ----------------
// StateID_ProcGoalSettleUp
// ----------------

void dGameDisplay_c::initializeState_ProcGoalSettleUp() {
    m_40c = 10;
    m_410 = 50;
    m_444 = 1;
    m_453 = true;
    mTimer = 0;

    dMultiMng_c::mspInstance->m_04 = dStageTimer_c::m_instance->convertToIGT();

    if (PauseManager_c::m_OtasukeAfter) {
        EffectCollectionCoinClear();
    }
}

void dGameDisplay_c::executeState_ProcGoalSettleUp() {
    if (mTimer < m_404) {
        mTimer++;
        return;
    }
    if (PauseManager_c::m_OtasukeAfter) {
        if (OtasukeSettle()) {
            mTimer = 0;
            SndAudioMgr::sInstance->startSystemSe(SE_SYS_SCORE_COUNT_FINISH, 1);
            mStateMgr.changeState(StateID_ProcGoalEnd);
        }
    } else {
        if (NormalSettle()) {
            mTimer = 0;
            if (!(dInfo_c::mGameFlag & 0x40)) {
                SndAudioMgr::sInstance->startSystemSe(SE_SYS_SCORE_COUNT_FINISH, 1);
            }
            mStateMgr.changeState(StateID_ProcGoalEnd);
        }
    }
}

void dGameDisplay_c::finalizeState_ProcGoalSettleUp() {}

// ----------------
// StateID_ProcGoalEnd
// ----------------

void dGameDisplay_c::initializeState_ProcGoalEnd() {}

void dGameDisplay_c::executeState_ProcGoalEnd() {
    if (mTimer < m_408) {
        mTimer++;
    } else {
        m_444 = 0;
    }
}

void dGameDisplay_c::finalizeState_ProcGoalEnd() {}


void dGameDisplay_c::Effect1UP(int player) {
    if (
        !mFader_c::mFader->isHidden() ||
        PauseManager_c::m_OtasukeAfter ||
        dScStage_c::m_miniGame ||
        dInfo_c::m_startGameInfo.mGameMode == dInfo_c::GAME_MODE_TITLE_REPLAY
    ) {
        return;
    }
    if (m1UpEffectCooldown[player] == 0) {
        m1UpEffectCooldown[player] = 15;

        nw4r::lyt::Pane *icon = mpNullPanes[N_marioIcon_00 + player];

        nw4r::math::MTX34 mtx = icon->GetGlobalMtx();

        mVec3_c tmp;
        tmp.x = mtx._03;
        tmp.y = mtx._13;
        tmp.z = 0.0f;
        dGameCom::getLytTo2DEff(tmp, false);
        mEf::createEffect("Wm_2d_1up01", 0, &tmp, nullptr, nullptr);

        tmp.x = mtx._03;
        tmp.y = mtx._13;
        tmp.z = 0.0f;
        dGameCom::getLytTo2DEff(tmp, true);
        mEf::createEffect("Wm_2d_1up02", 0, &tmp, nullptr, nullptr);
    }
}

void dGameDisplay_c::GrayColorSet(int player) {
    if (!mIsGray[player]) {
        static nw4r::ut::Color GrayColor(160, 160, 160, 255); // #A0A0A0
        static const int TPANE_IDX_TBL[] = {
            T_left_00, T_x_01,
            T_left_01, T_x_02,
            T_left_02, T_x_03,
            T_left_03, T_x_04
        };
        static const int PPANE_IDX_TBL[] = { P_marioIcon_00, P_luijiIcon_00, P_kinoB_00, P_kinoY_00 };

        mIsGray[player] = true;

        nw4r::lyt::Pane *icon1 = mpPicturePanes[PPANE_IDX_TBL[player]];
        nw4r::lyt::Material *mat1 = icon1->GetMaterial();
        mColorBackupIcon[player] = mat1->GetTevColor(1);
        mat1->SetTevColor(1, nw4r::g3d::detail::GetRGBAS10(GrayColor));

        nw4r::lyt::Pane *icon2 = mpTextBoxes[TPANE_IDX_TBL[player * 2 + 0]];
        nw4r::lyt::Material *mat2 = icon2->GetMaterial();
        mColorBackupNum[player] = mat2->GetTevColor(1);
        mat2->SetTevColor(1, nw4r::g3d::detail::GetRGBAS10(GrayColor));

        nw4r::lyt::Pane *icon3 = mpTextBoxes[TPANE_IDX_TBL[player * 2 + 1]];
        nw4r::lyt::Material *mat3 = icon3->GetMaterial();
        mColorBackupX[player] = mat3->GetTevColor(1);
        mat3->SetTevColor(1, nw4r::g3d::detail::GetRGBAS10(GrayColor));
    }
}

void dGameDisplay_c::ReturnGrayColorSet(int player) {
    if (mIsGray[player]) {
        static const int TPANE_IDX_TBL[] = {
            T_left_00, T_x_01,
            T_left_01, T_x_02,
            T_left_02, T_x_03,
            T_left_03, T_x_04
        };
        static const int PPANE_IDX_TBL[] = { P_marioIcon_00, P_luijiIcon_00, P_kinoB_00, P_kinoY_00 };

        mIsGray[player] = false;

        nw4r::lyt::Pane *icon1 = mpPicturePanes[PPANE_IDX_TBL[player]];
        icon1->GetMaterial()->SetTevColor(1, mColorBackupIcon[player]);

        nw4r::lyt::Pane *icon2 = mpTextBoxes[TPANE_IDX_TBL[player * 2]];
        icon2->GetMaterial()->SetTevColor(1, mColorBackupNum[player]);

        nw4r::lyt::Pane *icon3 = mpTextBoxes[TPANE_IDX_TBL[player * 2 + 1]];
        icon3->GetMaterial()->SetTevColor(1, mColorBackupX[player]);
    }
}

void dGameDisplay_c::EffectCollectionCoinClear() {
    static const int PPANE_OFF_TBL[] = { 0, 2, 4 };
    static const int PPANE_ON_TBL[] = { 1, 3, 5 };

    for (int i = 0; i < STAR_COIN_COUNT; i++) {
        mpPicturePanes[PPANE_OFF_TBL[i]]->SetVisible(true);
        if (mpPicturePanes[PPANE_ON_TBL[i]]->IsVisible()) {
            nw4r::lyt::Pane *icon = mpNullPanes[N_coin1st_00 + i];

            nw4r::math::MTX34 mtx = icon->GetGlobalMtx();

            mVec3_c tmp;
            tmp.x = mtx._03;
            tmp.y = mtx._13;
            tmp.z = 0.0f;
            dGameCom::getLytTo2DEff(tmp, false);
            mEf::createEffect("Wm_2d_starcoinvanish", 0, &tmp, nullptr, nullptr);
        }
        mpPicturePanes[PPANE_ON_TBL[i]]->SetVisible(false);
    }
}

void dGameDisplay_c::EffectCollectionCoinGet(int i) {
    nw4r::lyt::Pane *icon = mpNullPanes[N_coin1st_00 + i];

    nw4r::math::MTX34 mtx = icon->GetGlobalMtx();

    mVec3_c tmp;
    tmp.x = mtx._03;
    tmp.y = mtx._13;
    tmp.z = 0.0f;
    dGameCom::getLytTo2DEff(tmp, false);
    mEf::createEffect("Wm_2d_starcoinget", 0, &tmp, nullptr, nullptr);
}

void dGameDisplay_c::setPlayNum(int *remLives) {
    static const int PANE_INDEX_TBL[PLAYER_COUNT] = {
        T_left_00, T_left_01, T_left_02, T_left_03
    };

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (mPrevRemLives[i] == remLives[i]) {
            continue;
        }

        if (mPrevRemLives[i] < remLives[i]) {
            Effect1UP(i);
        }

        if (remLives[i] == 0) {
            GrayColorSet(i);
        } else if (mPrevRemLives[i] == 0) {
            ReturnGrayColorSet(i);
        }

        mPrevRemLives[i] = remLives[i];
        dGameCom::LayoutDispNumber(mPrevRemLives[i], c_PLAYNUM_DIGIT, mpTextBoxes[PANE_INDEX_TBL[i]], false);
    }
}

void dGameDisplay_c::setCoinNum(int numCoins) {
    if (!m_453 && mPrevCoins != numCoins) {
        mPrevCoins = numCoins;
        dGameCom::LayoutDispNumber(mPrevCoins, c_COINNUM_DIGIT, mpTextBoxes[T_coin_00], false);

        if (numCoins || m_444 || !mFader_c::mFader->isHidden()) {
            return;
        }
        if (
            dInfo_c::m_startGameInfo.mGameMode == dInfo_c::GAME_MODE_TITLE ||
            dInfo_c::m_startGameInfo.mGameMode == dInfo_c::GAME_MODE_TITLE_REPLAY
        ) {
            return;
        }

        nw4r::lyt::Pane *pane = mpNullPanes[N_coin_01];

        nw4r::math::MTX34 mtx = pane->GetGlobalMtx();

        mVec3_c efPos;
        efPos.x = mtx._03;
        efPos.y = mtx._13;
        efPos.z = 0.0f;

        dGameCom::getLytTo2DEff(efPos, false);
        mEf::createEffect("Wm_2d_coin100", 0, &efPos, nullptr, nullptr);
    }
}

void dGameDisplay_c::setTime(int time) {
    if (mPrevTime == time) {
        return;
    }

    mPrevTime = time;
    dGameCom::LayoutDispNumber(mPrevTime, c_TIME_DIGIT, mpTextBoxes[9], true);
}

void dGameDisplay_c::setCollect() {
    if (m_453) {
        return;
    }

    dMj2dGame_c *save = dSaveMng_c::m_instance->getSaveGame(-1);
    u8 w = dScStage_c::m_instance->getCurrWorld();
    u8 l = dScStage_c::m_instance->getCurrCourse();
    if (w >= WORLD_COUNT || l >= STAGE_COUNT) {
        return;
    }

    if (
        dInfo_c::m_startGameInfo.mGameMode == dInfo_c::GAME_MODE_TITLE ||
        dInfo_c::m_startGameInfo.mGameMode == dInfo_c::GAME_MODE_TITLE_REPLAY
    ) {
        return;
    }

    for (uint coinIdx = 0; coinIdx < STAR_COIN_COUNT; coinIdx++) {
        if (save->isCollectCoin(w, l, coinIdx) && (dInfo_c::m_startGameInfo.mGameMode == dInfo_c::GAME_MODE_NORMAL)) {
            mpPicturePanes[P_collectOff_00 + 2 * coinIdx]->SetVisible(false);
            mpPicturePanes[P_collection_00 + 2 * coinIdx]->SetVisible(true);
            if (m_3ec[coinIdx] != 2) {
                m_3ec[coinIdx] = 2;
            }
        } else if (dScStage_c::mCollectionCoin[coinIdx] != 4) {
            mpPicturePanes[P_collectOff_00 + 2 * coinIdx]->SetVisible(false);
            mpPicturePanes[P_collection_00 + 2 * coinIdx]->SetVisible(true);
            if (m_3ec[coinIdx] != 2) {
                m_3ec[coinIdx] = 2;
                EffectCollectionCoinGet(coinIdx);
            }
        } else {
            mpPicturePanes[P_collectOff_00 + 2 * coinIdx]->SetVisible(true);
            mpPicturePanes[P_collection_00 + 2 * coinIdx]->SetVisible(false);
            if (m_3ec[coinIdx] != 0) {
                m_3ec[coinIdx] = 0;
            }
        }
    }
    mLayout.calc();
}

void dGameDisplay_c::setScore(int score) {
    if (mPrevScore == score || mPrevScore >= MAX_DISPLAY_SCORE) {
        return;
    }

    // Only let 1 in 3 calls to 'setScore' actually update the scrore.
    if (++mScoreUpdateTimer < 2) {
        return;
    }

    mScoreUpdateTimer = 0;
    mPrevScore = score;
    if (score >= MAX_DISPLAY_SCORE) {
        mPrevScore = MAX_DISPLAY_SCORE;
    }

    dGameCom::LayoutDispNumber(mPrevScore, c_SCORE_DIGIT, mpTextBoxes[T_score_00], true);
}

void dGameDisplay_c::RestCoinAnimeSetup() {
    if (PauseManager_c::m_OtasukeAfter) {
        m_449 = true;
    }
}
