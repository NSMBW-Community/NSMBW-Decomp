#include <game/bases/d_a_player_manager.hpp>
#include <game/bases/d_s_stage.hpp>

u8 daPyMng_c::mActPlayerInfo;

int daPyMng_c::m_playerID[PLAYER_COUNT];
int daPyMng_c::m_yoshiID[PLAYER_COUNT];
int daPyMng_c::mCourseInList[PLAYER_COUNT];
int daPyMng_c::m_yoshiFruit[PLAYER_COUNT];
int daPyMng_c::mPlayerEntry[PLAYER_COUNT];
PLAYER_TYPE_e daPyMng_c::mPlayerType[PLAYER_COUNT];
PLAYER_POWERUP_e daPyMng_c::mPlayerMode[PLAYER_COUNT];
u32 daPyMng_c::mCreateItem[PLAYER_COUNT];
int daPyMng_c::mRest[PLAYER_COUNT];
int daPyMng_c::mCoin[PLAYER_COUNT];
int daPyMng_c::m_quakeTimer[PLAYER_COUNT];
u32 daPyMng_c::m_quakeEffectFlag[PLAYER_COUNT];
daPyDemoMng_c daPyMng_c::mDemoManager;
dMultiMng_c daPyMng_c::mMultiManager;
dAttention_c daPyMng_c::mAttention;
dPyEffectMng_c daPyMng_c::mEffectMng;

daYoshi_c *daPyMng_c::createYoshi(mVec3_c &pos, int color, dAcPy_c *player) {
    if (player == nullptr) {
        u32 param = ACTOR_PARAM_GEN(daYoshi_c, Color, color);
        param |= 0x10000;
        return (daYoshi_c *) dActor_c::construct(fProfile::YOSHI, param, &pos, nullptr, 0);
    }

    u32 param = 0;
    param |= ACTOR_PARAM_GEN(daYoshi_c, Direction, ACTOR_PARAM_EXTERNAL(dAcPy_c, player->mParam, Direction));
    param |= ACTOR_PARAM_GEN(daYoshi_c, Color, color);
    daYoshi_c *yoshi = (daYoshi_c *) dActor_c::construct(fProfile::YOSHI, param, &pos, nullptr, 0);
    if (yoshi != nullptr && yoshi->fn_8014eb70(player, 1)) {
        yoshi->setCreateAction(ACTOR_PARAM_EXTERNAL(dAcPy_c, player->mParam, CreateAction));
    }
    return yoshi;
}

void daPyMng_c::initGame() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        mPlayerMode[i] = POWERUP_NONE;
        mCreateItem[i] = 0;
    }

    mPlayerType[0] = PLAYER_MARIO;
    mPlayerEntry[0] = 0;
    mPlayerType[1] = PLAYER_LUIGI;
    mPlayerEntry[1] = 0;
    mPlayerType[2] = PLAYER_BLUE_TOAD;
    mPlayerEntry[2] = 0;
    mPlayerType[3] = PLAYER_YELLOW_TOAD;
    mPlayerEntry[3] = 0;

    mActPlayerInfo |= 1;
    setDefaultParam();
    mBonusNoCap = 0;
    mKinopioCarryCount = 0;
}

void daPyMng_c::initStage() {
    checkCorrectCreateInfo();
    mNum = 0;
    mCtrlPlrNo = 0;
    mActPlayerInfo = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        setPlayer(i, nullptr);
        m_star_time[i] = 0;
        m_star_count[i] = 0;
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (mPlayerEntry[i]) {
            addNum(i);
        }
    }
    if (dScStage_c::getCourseIn()) {
        if (dInfo_c::m_instance->m_af4 >= 0 &&
            isEntryNum1() &&
            dInfo_c::m_instance->mCyuukan.mIsKinopioInChuukan
        ) {
            for (int i = 0; i < PLAYER_COUNT; i++) {
                if (!mPlayerEntry[i]) {
                    fn_8005f570(POWERUP_NONE, i);
                    break;
                }
            }
        }
    }
    mTimeUpPlayerNum = 0;
    mAllBalloon = 0;
    mPauseEnableInfo = 0;
    mPauseDisable = 0;
    mStopTimerInfo = 0;
    mStopTimerInfoOld = 0;
    mQuakeTrigger = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        m_quakeTimer[i] = 0;
        m_quakeEffectFlag[i] = 0;
    }
    mBgmState = 0;
    checkBonusNoCap();
    mKinopioCarryCount = 0;
    daPyDemoMng_c::mspInstance->initStage();
    dMultiMng_c::mspInstance->initStage();
}
