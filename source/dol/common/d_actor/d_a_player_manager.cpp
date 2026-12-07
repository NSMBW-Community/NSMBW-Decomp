#include <game/common/d_actor/d_a_player_manager.hpp>
#include <game/common/d_actor/d_a_player_label.hpp>
#include <game/common/d_bg_parameter.hpp>
#include <game/common/d_course_data.hpp>
#include <game/common/d_game_com.hpp>
#include <game/common/d_next.hpp>
#include <game/common/d_pause_manager.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/common/d_score_manager.hpp>
#include <game/common/d_stage_timer.hpp>
#include <constants/sound_list.h>

namespace {

static int scRestMax = MAX_LIVES;
static int scCoinMax = MAX_COINS;
static int scScoreMax = MAX_SCORE;

} // namespace

fBaseID_e daPyMng_c::m_playerID[PLAYER_COUNT];
fBaseID_e daPyMng_c::m_yoshiID[PLAYER_COUNT];
int daPyMng_c::mCourseInList[PLAYER_COUNT];
int daPyMng_c::m_yoshiFruit[PLAYER_COUNT];
int daPyMng_c::mPlayerEntry[PLAYER_COUNT];
daPyLabel::Type_e daPyMng_c::mPlayerType[PLAYER_COUNT];
daPyLabel::Mode_e daPyMng_c::mPlayerMode[PLAYER_COUNT];
u32 daPyMng_c::mCreateItem[PLAYER_COUNT];
int daPyMng_c::mRest[PLAYER_COUNT];
int daPyMng_c::mCoin[PLAYER_COUNT];
int daPyMng_c::m_quakeTimer[PLAYER_COUNT];
u32 daPyMng_c::m_quakeEffectFlag[PLAYER_COUNT];
daPyDemoMng_c daPyMng_c::mDemoManager;
dMultiMng_c daPyMng_c::mMultiManager;
dAttention_c daPyMng_c::mAttention;
dPyEffectMng_c daPyMng_c::mEffectMng;

int daPyMng_c::mNum;
u32 daPyMng_c::mCtrlPlrNo;
u8 daPyMng_c::mActPlayerInfo;
u8 daPyMng_c::m_yoshiColor[PLAYER_COUNT];
s16 daPyMng_c::m_star_time[PLAYER_COUNT];
s16 daPyMng_c::m_star_count[PLAYER_COUNT];
int daPyMng_c::mScore;
daPyLabel::Mode_e daPyMng_c::mKinopioMode;
int daPyMng_c::mTimeUpPlayerNum;
int daPyMng_c::mAllBalloon;
int daPyMng_c::mPauseEnableInfo;
BOOL daPyMng_c::mPauseDisable;
int daPyMng_c::mStopTimerInfo;
int daPyMng_c::mStopTimerInfoOld;
BOOL daPyMng_c::mQuakeTrigger;
u32 daPyMng_c::mBgmState;
BOOL daPyMng_c::mBonusNoCap;
int daPyMng_c::mKinopioCarryCount;

// For every NextGotoType_e:
// [0]: X offset
// [1]: Y offset
// [2]: Additional X offset if NEXT_GOTO_FLAG_6 is not set.
const float l_start_pos_ofs[NEXT_GOTO_COUNT][3] = {
    { 0.0f, -16.0f, 8.0f },
    { 0.0f, -16.0f, 8.0f },
    { 16.0f, -16.0f, 0.0f },
    { 16.0f, -32.0f, 0.0f },
    { 16.0f, -16.0f, 0.0f },
    { 16.0f, -32.0f, 0.0f },
    { 0.0f, -32.0f, 0.0f },
    { 0.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 0.0f },
    { 8.0f, -16.0f, 0.0f },
    { 8.0f, -16.0f, 0.0f },
    { 8.0f, -16.0f, 0.0f },
    { 8.0f, -16.0f, 0.0f },
    { 8.0f, -16.0f, 0.0f },
    { 8.0f, -16.0f, 0.0f },
    { 0.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 8.0f },
    { 8.0f, -32.0f, 8.0f },
    { 0.0f, -16.0f, 8.0f },
    { 0.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -16.0f, 8.0f },
};

daYoshi_c *daPyMng_c::createYoshi(mVec3_c &pos, int color, dAcPy_c *player) {
    if (player == nullptr) {
        u32 param =
            ACTOR_PARAM_GEN_MASKED(daYoshi_c, Color, color) |
            ACTOR_PARAM_GEN_MASKED(daYoshi_c, BeginType, 1);
        return (daYoshi_c *) dActor_c::construct(fProf::YOSHI, param, &pos, nullptr, 0);
    }

    u32 param =
        ACTOR_PARAM_GEN_MASKED(daYoshi_c, Direction, ACTOR_PARAM_EXTERNAL(dAcPy_c, player->mParam, Direction)) |
        ACTOR_PARAM_GEN_MASKED(daYoshi_c, Color, color);
    daYoshi_c *yoshi = (daYoshi_c *) dActor_c::construct(fProf::YOSHI, param, &pos, nullptr, 0);
    if (yoshi != nullptr && yoshi->setRideOnPlayer(player, daYoshi_c::RIDE_TYPE_1)) {
        yoshi->setCreateAction(ACTOR_PARAM_EXTERNAL(dAcPy_c, player->mParam, CreateAction));
    }
    return yoshi;
}

void daPyMng_c::initGame() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        setPlayerEntry(i, FALSE);
        setPlayerType(i, daPyLabel::scTypeBaseTable[i]);
        setPlayerMode(getPlayerType(i), daPyLabel::NORMAL);
        setCreateItem(getPlayerType(i), CREATE_ITEM_NONE);
    }
    setPlayer(0);
    setDefaultParam();
    mBonusNoCap = FALSE;
    mKinopioCarryCount = 0;
}

void daPyMng_c::initStage() {
    checkCorrectCreateInfo();
    mNum = 0;
    mCtrlPlrNo = 0;
    mActPlayerInfo = 0;

    for (int i = 0; i < PLAYER_COUNT; i++) {
        setPlayer(i, nullptr);
        setStarTime(i, 0);
        setStarCount(i, 0);
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i)) {
            addNum(i);
        }
    }

    if (
        dScStage_c::getInstance()->getCourseIn() &&
        dInfo_c::m_instance->m_af4 >= 0 &&
        isSingleplayer() &&
        dInfo_c::m_instance->mCyuukan.mIsKinopioInChuukan
    ) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            if (!getPlayerEntry(i)) {
                entryItemKinopio(daPyLabel::NORMAL, i);
                break;
            }
        }
    }

    mTimeUpPlayerNum = 0;
    mAllBalloon = FALSE;
    mPauseEnableInfo = 0;
    mPauseDisable = FALSE;
    mStopTimerInfo = 0;
    mStopTimerInfoOld = 0;
    mQuakeTrigger = FALSE;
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

void daPyMng_c::exitStage() {}

void daPyMng_c::courseIn() {
    createCourseInit();
    mPauseDisable = FALSE;
    daPyDemoMng_c::mspInstance->initCourseIn();
}

void daPyMng_c::setDefaultParam() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        m_playerID[i] = BASE_ID_NULL;
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        m_yoshiID[i] = BASE_ID_NULL;
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        setRest(getPlayerType(i), STARTING_LIVES_COUNT);
        setCoin(getPlayerType(i), 0);
    }
    mScore = 0;
}

mVec3_c daPyMng_c::getPlayerSetPos(u8 fileIdx, u8 gotoNo) {
    dCdFile_c *file = dCd_c::m_instance->getFileP(fileIdx);
    sNextGotoData *ngt = file->getNextGotoP(gotoNo);

    mVec3_c pos(ngt->mX, -(float) ngt->mY, 0.0f);

    int flags = ngt->mFlags;
    int createAction = ngt->mType;

    pos.x += l_start_pos_ofs[createAction][0];
    pos.y += l_start_pos_ofs[createAction][1];

    if ((flags & NEXT_GOTO_FLAG_6) == 0) {
        pos.x += l_start_pos_ofs[createAction][2];
    }
    return pos;
}

u8 daPyMng_c::getPlayerCreateAction() {
    dCdFile_c *f = dCd_c::m_instance->getFileP(dScStage_c::m_instance->mCurrFile);
    sNextGotoData *ngt = f->getNextGotoP(dScStage_c::m_instance->mCurrGotoNo);

    return ngt->mType;
}

bool daPyMng_c::create(int num, mVec3_c *pos, int createAction, u8 dir) {
    if (getPlayerEntry(num)) {
        u32 param = ACTOR_PARAM_GEN_MASKED(dAcPy_c, PlayerNo, num) |
                    ACTOR_PARAM_GEN_MASKED(dAcPy_c, CreateAction, createAction) |
                    ACTOR_PARAM_GEN_MASKED(dAcPy_c, Direction, dir);
        dActor_c::construct(fProf::PLAYER, param, pos, nullptr, 0);
        return true;
    }
    return false;
}

void daPyMng_c::createCourseInit() {
    dScStage_c *stage = dScStage_c::getInstance();

    int playerCreateAction = getPlayerCreateAction();
    if (
        playerCreateAction != NEXT_GOTO_TYPE_LEVEL_ENTRANCE &&
        playerCreateAction != NEXT_GOTO_TYPE_1 &&
        playerCreateAction != NEXT_GOTO_TYPE_BOSS
    ) {
        // Entrance types where the players spawn in a demo state
        daPyDemoMng_c::mspInstance->copyCourseOutList_to_DemoList();
        mVec3_c setPos = getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
        u8 dir = (setPos.x <= dGameCom::getDispCenterX()) ? DIR_LR_R : DIR_LR_L;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            create(i, &setPos, playerCreateAction, dir);
        }
        return;
    }

    daPyDemoMng_c::mspInstance->init();
    decideCtrlPlrNo();

    if (dScStage_c::m_isStaffCredit) {
        static const float scStaffCreditCenterDispPosX = { 504.0f };
        static const float scStaffCreditOffsetX[PLAYER_COUNT] = { -184.0f, 200.0f, -208.0f, 224.0f };
        static const float scStaffCreditOffsetY[PLAYER_COUNT] = { -48.0f, -48.0f, 0.0f, 0.0f };
        mVec3_c setPos = getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
        setPos.x = scStaffCreditCenterDispPosX;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            float offX = scStaffCreditOffsetX[i];
            mVec3_c pos(setPos.x + offX, setPos.y + scStaffCreditOffsetY[i], setPos.z);
            u8 dir = (offX < 0.0f) ? 0 : 1;
            create(i, &pos, playerCreateAction, dir);
        }
        return;
    }

    mVec3_c setPos = getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);

    dCdFile_c *file = dCd_c::getInstance()->getFileP(stage->mCurrFile);
    u8 isAmbush = file->mpOptions->mIsAmbush;
    if (dScStage_c::getCourseIn() && dInfo_c::m_instance->m_af4 >= 0) {
        setPos = dInfo_c::m_instance->mCyuukan.getPlayerSetPos();
        isAmbush = dInfo_c::m_instance->mCyuukan.mAmbushType & 1;
    }

    int playerOrder[PLAYER_COUNT] = { -1, -1, -1, -1 };
    if (dScStage_c::m_gameMode == dInfo_c::GAME_MODE_TITLE) {
        // The title screen uses the "default" player order
        for (int i = 0; i < PLAYER_COUNT; i++) {
            playerOrder[i] = i;
        }
    } else {
        // Randomize the player order for other game modes
        float randVals[PLAYER_COUNT];
        for (int i = 0; i < PLAYER_COUNT; i++) {
            randVals[i] = dGameCom::rnd() + 0.1f;
        }

        int pos = 0;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            float val = randVals[i];

            for (int j = 0; j < PLAYER_COUNT; j++) {
                if (playerOrder[j] == -1) {
                    pos = j;
                    break;
                } else if (val < randVals[playerOrder[j]]) {
                    pos = j;
                    break;
                }
            }

            for (int j = PLAYER_COUNT - 1; j > pos; j--) {
                playerOrder[j] = playerOrder[j - 1];
            }

            playerOrder[pos] = i;
        }
    }

    int playerCount = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i) && !isCreateBalloon(i)) {
            playerCount++;
        }
    }

    if (!isAmbush) {
        setPos.x += (playerCount - 1) * 12.0f;
    } else {
        setPos.x -= (playerCount - 1) * 12.0f;
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (
            playerOrder[i] != -1 &&
            create(playerOrder[i], &setPos, playerCreateAction, isAmbush) &&
            !isCreateBalloon(playerOrder[i])
        ) {
            if (!isAmbush) {
                setPos.x -= 24.0f;
            } else {
                setPos.x += 24.0f;
            }
        }
    }
}

bool daPyMng_c::createPlayerBlockJump(mVec3_c &pos, daPyLabel::Mode_e powerup, bool isFall) {
    static const int scCreateKind[] = { NEXT_GOTO_TYPE_BOSS_JUMP_R, NEXT_GOTO_TYPE_BOSS_FALL };

    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *player = getPlayer(i);
        if (player == nullptr) {
            entryItemKinopio(powerup, i);
            create(i, &pos, scCreateKind[isFall], 0);
            return true;
        }
    }
    return false;
}

void daPyMng_c::entryItemKinopio(daPyLabel::Mode_e powerup, int plrNo) {
    setPlayer(plrNo);
    setPlayerEntry(plrNo, TRUE);
    setCreateItem(getPlayerType(plrNo), CREATE_ITEM_KINOPIO);
    mKinopioMode = powerup;
}

void daPyMng_c::update() {
    checkLastAlivePlayer();

    dGameDisplay_c *gameDisplay = dScStage_c::getGameDisplay();
    if (gameDisplay != nullptr) {
        int rest[PLAYER_COUNT] = {
            getRest(daPyLabel::MARIO),
            getRest(daPyLabel::LUIGI),
            getRest(daPyLabel::YELLOW_TOAD),
            getRest(daPyLabel::BLUE_TOAD)
        };

        gameDisplay->setPlayNum(rest);
        gameDisplay->setCoinNum(getCoinAll());
        gameDisplay->setScore(mScore);
        gameDisplay->setCollect();
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (m_quakeTimer[i] != 0) {
            m_quakeTimer[i]--;
            if (m_quakeTimer[i] == 0) {
                m_quakeEffectFlag[i] = 0;
            }
        }
    }

    if (dNext_c::m_instance->mNextDataSet) {
        daPlBase_c *player;
        bool ok = false;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            if (checkPlayer(i)) {
                player = getCtrlPlayer(i);
                if (player != nullptr && !player->isStatus(daPlBase_c::STATUS_64) && !player->isWaitFrameCountMax()) {
                    ok = true;
                }
            }
        }
        if (!ok) {
            dNext_c::m_instance->mMultiplayerDelay = 0;
        }
    }

    if (dQuake_c::m_instance->mFlags & (dQuake_c::FLAG_3 | dQuake_c::FLAG_4 | dQuake_c::FLAG_5)) {
        if (mQuakeTrigger == FALSE) {
            for (int i = 0; i < PLAYER_COUNT; i++) {
                daPlBase_c *player = getCtrlPlayer(i);
                if (player != nullptr) {
                    if (dQuake_c::m_instance->mFlags & dQuake_c::FLAG_5) {
                        player->onStatus(daPlBase_c::STATUS_QUAKE_BIG);
                    } else if (dQuake_c::m_instance->mFlags & dQuake_c::FLAG_3) {
                        player->onStatus(daPlBase_c::STATUS_QUAKE_SMALL);
                    } else if (m_quakeEffectFlag[i] == 0) {
                        player->onStatus(daPlBase_c::STATUS_QUAKE_SMALL);
                    }
                }
            }
        }
        mQuakeTrigger = TRUE;
    } else {
        mQuakeTrigger = FALSE;
    }

    if (!mPauseDisable) {
        PauseManager_c::m_instance->setPauseEnable(true);
    } else {
        PauseManager_c::m_instance->setPauseEnable(false);
    }

    if (mStopTimerInfo != mStopTimerInfoOld) {
        if (mStopTimerInfo != 0) {
            dStageTimer_c::m_instance->mIsPaused = true;
        } else {
            dStageTimer_c::m_instance->mIsPaused = false;
        }
        mStopTimerInfoOld = mStopTimerInfo;
    }

    daPyDemoMng_c::mspInstance->update();
    dPyEffectMng_c::mspInstance->update();
}

bool daPyMng_c::isPlayerPauseEnable(s8 plrNo) {
    if (checkPlayer(plrNo) && mPauseEnableInfo & (1 << plrNo)) {
        return true;
    }
    return false;
}

void daPyMng_c::setPlayer(int plrNo, dAcPy_c *player) {
    if (player == nullptr) {
        m_playerID[plrNo] = BASE_ID_NULL;
    } else {
        m_playerID[plrNo] = player->getID();
    }
}

dAcPy_c *daPyMng_c::getPlayer(int plrNo) {
    return (dAcPy_c *) fManager_c::searchBaseByID(m_playerID[plrNo]);
}

void daPyMng_c::decideCtrlPlrNo() {
    for (u8 i = 0; i < PLAYER_COUNT; i++) {
        if (checkPlayer(i)) {
            mCtrlPlrNo = i;
            break;
        }
    }
}

bool daPyMng_c::setYoshi(daPlBase_c *yoshi) {
    if (yoshi == nullptr) {
        return false;
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (m_yoshiID[i] == BASE_ID_NULL) {
            m_yoshiID[i] = yoshi->getID();
            return true;
        }
    }
    return false;
}

void daPyMng_c::releaseYoshi(daPlBase_c *yoshi) {
    if (yoshi == nullptr) {
        return;
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (m_yoshiID[i] == yoshi->getID()) {
            m_yoshiID[i] = BASE_ID_NULL;
            return;
        }
    }
}

daYoshi_c *daPyMng_c::getYoshi(int plrNo) {
    daYoshi_c *yoshi;

    for (int i = 0; i < PLAYER_COUNT; i++) {
        yoshi = (daYoshi_c *) fManager_c::searchBaseByID(m_yoshiID[i]);
        if (yoshi != nullptr && yoshi->getPlrNo() == plrNo) {
            return yoshi;
        }
    }

    return nullptr;
}

int daPyMng_c::getYoshiNum() {
    int num = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (fManager_c::searchBaseByID(m_yoshiID[i]) != nullptr) {
            num++;
        }
    }
    return num;
}

daYoshi_c *daPyMng_c::getYoshiDirectP(int yoshiNo) {
    return (daYoshi_c *) fManager_c::searchBaseByID(m_yoshiID[yoshiNo]);
}

daPlBase_c *daPyMng_c::getCtrlPlayer(int plrNo) {
    dAcPy_c *player = getPlayer(plrNo);
    if (player == nullptr) {
        return nullptr;
    }

    daYoshi_c *yoshi = player->getRideYoshi();
    if (yoshi != nullptr) {
        return yoshi;
    } else {
        return player;
    }
}

dPyMdlMng_c::ModelType_e daPyMng_c::getCourseInPlayerModelType(u8 plrNo) {
    static const dPyMdlMng_c::ModelType_e scModelTypeDt[PLAYER_COUNT] = {
        dPyMdlMng_c::MODEL_TYPE_MARIO,
        dPyMdlMng_c::MODEL_TYPE_LUIGI,
        dPyMdlMng_c::MODEL_TYPE_YELLOW_TOAD,
        dPyMdlMng_c::MODEL_TYPE_BLUE_TOAD
    };

    if (getCreateItem(getPlayerType(plrNo)) & CREATE_ITEM_KINOPIO) {
        return dPyMdlMng_c::MODEL_TYPE_ITEM_KINOPIO;
    } else {
        return scModelTypeDt[getPlayerType(plrNo)];
    }
}

void daPyMng_c::setCarryOverYoshiInfo(u8 plrNo, u8 yoshiColor, int fruitCount) {
    m_yoshiColor[plrNo] = yoshiColor;
    m_yoshiFruit[plrNo] = fruitCount;
}

int daPyMng_c::getYoshiColor(u8 plrNo) {
    return m_yoshiColor[plrNo];
}

int daPyMng_c::getYoshiFruit(u8 plrNo) {
    return m_yoshiFruit[plrNo];
}

u8 daPyMng_c::getActScrollInfo() {
    u8 res = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i)) {
            dAcPy_c *player = getPlayer(i);
            if (player != nullptr) {
                if (player->mScrollMode != dAcPy_c::SCROLL_MODE_NO_AFFECT) {
                    res |= (1 << i);
                }
            } else {
                res |= (1 << i);
            }
        }
    }
    return res;
}

int daPyMng_c::getScrollNum() {
    u8 num = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i)) {
            dAcPy_c *player = getPlayer(i);
            if (player != nullptr) {
                if (player->mScrollMode != dAcPy_c::SCROLL_MODE_NO_AFFECT) {
                    num++;
                }
            } else {
                num++;
            }
        }
    }
    return num;
}

bool daPyMng_c::addNum(int plrNo) {
    u32 mask = plrNoFlag(plrNo);
    if (!(mActPlayerInfo & mask)) {
        mActPlayerInfo |= mask;
        dAcPy_c *player = getPlayer(plrNo);
        if (player == nullptr || !player->isItemKinopio()) {
            addNum();
        }
        return true;
    }

    return false;
}

bool daPyMng_c::decNum(int plrNo) {
    u32 mask = plrNoFlag(plrNo);
    if (mActPlayerInfo & mask) {
        mActPlayerInfo &= ~mask;
        dAcPy_c *player = getPlayer(plrNo);
        if (player == nullptr || !player->isItemKinopio()) {
            decNum();
        }
        decideCtrlPlrNo();
        return true;
    }

    return false;
}

void daPyMng_c::addNum() {
    if (mNum < PLAYER_COUNT) {
        mNum++;
    }
}

void daPyMng_c::decNum() {
    if (mNum > 0) {
        mNum--;
    }
}

int daPyMng_c::getNumInGame() {
    u8 num = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i) && getRest(getPlayerType(i)) > 0) {
            num++;
        }
    }
    return num;
}

int daPyMng_c::getEntryNum() {
    u8 num = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i)) {
            num++;
        }
    }
    return num;
}

int daPyMng_c::getItemKinopioNum() {
    u8 num = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *player = getPlayer(i);
        if (player != nullptr && player->isItemKinopio()) {
            num++;
        }
    }
    return num;
}

daPlBase_c *daPyMng_c::getItemKinopio() {
    dAcPy_c *player;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        player = getPlayer(i);
        if (player != nullptr && player->isItemKinopio()) {
            return player;
        }
    }

    return nullptr;
}

int daPyMng_c::getPlayerNo(daPyLabel::Type_e type) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerType(i) == type) {
            return i;
        }
    }
    return -1;
}

bool daPyMng_c::changeItemKinopioPlrNo(int &plrNo) {
    dAcPy_c *player = getPlayer(plrNo);
    if (player != nullptr && player->isItemKinopio()) {
        plrNo = 0;
        return true;
    }
    return false;
}

int daPyMng_c::getCourseInListPlrNo(int i) {
    return mCourseInList[i];
}

int daPyMng_c::getCoinAll() {
    int total = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        total += getCoin(getPlayerType(i));
    }
    return total;
}

void daPyMng_c::incCoin(int plrNo) {
    changeItemKinopioPlrNo(plrNo);
    dMultiMng_c::mspInstance->incCoin(plrNo);
    if (getCoinAll() >= scCoinMax) {
        BOOL playSound = TRUE;
        if (isMultiplayer()) {
            playSound = FALSE;
            u32 flags = 0;
            mVec2_c screenMid(
                dBgParameter_c::ms_Instance_p->xMid(),
                dBgParameter_c::ms_Instance_p->yMid()
            );
            for (int i = 0; i < PLAYER_COUNT; i++) {
                if (getPlayerEntry(i)) {
                    flags |= dAudio::getRemotePlayer(i);
                }
            }
            dAudio::SoundEffectID_t(SE_SYS_100COIN_ONE_UP).playMapSound(screenMid, flags);
            dAudio::SoundEffectID_t(SE_SYS_100COIN_ONE_UP_RC).playMapSound(screenMid, flags);
        }

        dAcPy_c *player;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            if (getPlayerEntry(i)) {
                player = getPlayer(i);
                if (player != nullptr && !player->isStatus(daPlBase_c::STATUS_OUT_OF_PLAY)) {
                    dScoreMng_c::m_instance->Pl_Score_Set(8, i, playSound);
                } else {
                    addRest(i, 1, playSound);
                }
            }
        }

        for (int i = 0; i < PLAYER_COUNT; i++) {
            setCoin(getPlayerType(i), 0);
        }
    } else {
        incCoin(getPlayerType(plrNo));
    }
}

void daPyMng_c::addRest(int plrNo, int add, bool withSound) {
    changeItemKinopioPlrNo(plrNo);
    if (withSound == true) {
        mVec2_c screenMid(
            dBgParameter_c::ms_Instance_p->xMid(),
            dBgParameter_c::ms_Instance_p->yMid()
        );
        dAudio::SoundEffectID_t(SE_SYS_ONE_UP).playMapSound(screenMid, dAudio::getRemotePlayer(plrNo));
        dAudio::SoundEffectID_t(SE_SYS_ONE_UP_RC).playMapSound(screenMid, dAudio::getRemotePlayer(plrNo));
    }

    int newRest = getRest(getPlayerType(plrNo)) + add;
    if (newRest >= scRestMax) {
        newRest = scRestMax;
    }
    setRest(getPlayerType(plrNo), newRest);
}

void daPyMng_c::incRestAll(bool withSound) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerEntry(i)) {
            addRest(i, 1, withSound);
        }
    }
}

int daPyMng_c::decRest(int plrNo) {
    changeItemKinopioPlrNo(plrNo);
    SndAudioMgr::sInstance->startSystemSe(SE_SYS_ONE_DOWN, dAudio::getRemotePlayer(plrNo));
    int newRest = getRest(getPlayerType(plrNo));
    if (getRest(getPlayerType(plrNo)) <= 0) {
        newRest = 0;
    } else {
        setRest(getPlayerType(plrNo), newRest - 1);
        if (getPlayerType(plrNo) == 0) {
            mBonusNoCap = FALSE;
        }
        newRest--;
    }
    return newRest;
}

void daPyMng_c::addScore(int score, int plrNo) {
    int newScore = score + mScore;
    if (newScore >= scScoreMax) {
        mScore = scScoreMax;
    } else {
        mScore = newScore;
    }

    if (plrNo >= 0 && plrNo < PLAYER_COUNT) {
        changeItemKinopioPlrNo(plrNo);
        dMultiMng_c::mspInstance->addScore(score, plrNo);
    }
}

void daPyMng_c::setCourseInStarBGM() {
    if (mBgmState & BGM_STATE_STAR) {
        SndSceneMgr::sInstance->onGameStateBit(SndSceneMgr::GAME_STATE_2);
    }
}

void daPyMng_c::startStarBGM() {
    if (!(mBgmState & BGM_STATE_STAR)) {
        mBgmState |= BGM_STATE_STAR;
        SndSceneMgr::sInstance->onGameStateBit(SndSceneMgr::GAME_STATE_2);
    }
}

void daPyMng_c::stopStarBGM() {
    if (mBgmState & BGM_STATE_STAR) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            dAcPy_c *player = getPlayer(i);
            if (player != nullptr && player->mStarTimer >= 60) {
                return;
            }
        }
        mBgmState &= ~BGM_STATE_STAR;
        SndSceneMgr::sInstance->offGameStateBit(SndSceneMgr::GAME_STATE_2);
    }
}

void daPyMng_c::startMissBGM(int plrNo) {
    dAcPy_c *player = getPlayer(plrNo);
    if (player != nullptr && !player->isItemKinopio() && player->m_7c) {
        SndSceneMgr::sInstance->startMiss();
    }
}

void daPyMng_c::startYoshiBGM() {
    if (!(mBgmState & BGM_STATE_YOSHI)) {
        mBgmState |= BGM_STATE_YOSHI;
        SndSceneMgr::sInstance->onGameStateBit(SndSceneMgr::GAME_STATE_9);
    }
}

void daPyMng_c::stopYoshiBGM() {
    if (mBgmState & BGM_STATE_YOSHI) {
        dAcPy_c *player;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            player = getPlayer(i);
            if (player != nullptr && player->isStatus(daPlBase_c::STATUS_RIDE_YOSHI)) {
                return;
            }
        }
        mBgmState &= ~BGM_STATE_YOSHI;
        SndSceneMgr::sInstance->offGameStateBit(SndSceneMgr::GAME_STATE_9);
    }
}

void daPyMng_c::checkLastAlivePlayer() {
    if (isMultiplayer()) {
        if (getNum() <= 1) {
            if (!(mBgmState & BGM_STATE_LAST_ALIVE)) {
                mBgmState |= BGM_STATE_LAST_ALIVE;
                SndSceneMgr::sInstance->onGameStateBit(SndSceneMgr::GAME_STATE_10);
            }
        } else {
            if (mBgmState & BGM_STATE_LAST_ALIVE) {
                mBgmState &= ~BGM_STATE_LAST_ALIVE;
                SndSceneMgr::sInstance->offGameStateBit(SndSceneMgr::GAME_STATE_10);
            }
        }
    }
}

void daPyMng_c::executeLastPlayer() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        daYoshi_c *yoshi = (daYoshi_c *) fManager_c::searchBaseByID(m_yoshiID[i]);
        if (yoshi != nullptr) {
            yoshi->executeLastPlayer();
        }
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *player = getPlayer(i);
        if (player != nullptr) {
            player->executeLastPlayer();
        }
    }
}

void daPyMng_c::executeLastAll() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        daYoshi_c *yoshi = (daYoshi_c *) fManager_c::searchBaseByID(m_yoshiID[i]);
        if (yoshi != nullptr) {
            yoshi->executeLastAll();
        }
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        dAcPy_c *player = getPlayer(i);
        if (player != nullptr) {
            player->executeLastAll();
        }
    }
}

bool daPyMng_c::deleteCullingYoshi() {
    mVec2_c screenMid(
        dBgParameter_c::ms_Instance_p->xMid(),
        dBgParameter_c::ms_Instance_p->yMid()
    );

    daYoshi_c *yoshi;
    daYoshi_c *cullingYoshi = nullptr;
    float farthest = 0.0f;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        yoshi = (daYoshi_c *) fManager_c::searchBaseByID(m_yoshiID[i]);
        if (
            yoshi != nullptr &&
            !yoshi->isDeleteRequested() &&
            yoshi->getPlrNo() == -1 &&
            yoshi->isStatus(daPlBase_c::STATUS_DISPLAY_OUT_DEAD)
        ) {
            mVec2_c yoshiPos(yoshi->mPos.x, yoshi->mPos.y);
            float distance = (screenMid - yoshiPos).length();
            if (distance > farthest) {
                farthest = distance;
                cullingYoshi = yoshi;
            }
        }
    }

    if (cullingYoshi != nullptr) {
        cullingYoshi->deleteRequest();
        return true;
    }

    return false;
}

void daPyMng_c::setHipAttackQuake(int quakeType, u8 plrNo) {
    if (plrNo == -1) {
        return;
    }

    if (quakeType == 2) {
        dQuake_c::m_instance->shockMotor(plrNo, dQuake_c::TYPE_7, 0, 0);
    } else {
        m_quakeTimer[plrNo] = 5;
        m_quakeEffectFlag[plrNo] = 0;
        int num = 0;
        if (!dScStage_c::m_isStaffCredit) {
            for (int i = 0; i < PLAYER_COUNT; i++) {
                if (i != plrNo && m_quakeTimer[i] != 0) {
                    m_quakeTimer[i] = 5;
                    num++;
                }
            }
        }

        if (num != 0) {
            static const dAudio::SoundEffectID_t scCombiHipAttackSe[PLAYER_COUNT - 1] = {
                SE_PLY_HPDP_SPECIAL_TWO,
                SE_PLY_HPDP_SPECIAL_THREE,
                SE_PLY_HPDP_SPECIAL_FOUR
            };
            if (num == 1 || num == 2 || num == 3) {
                SndAudioMgr::sInstance->startSystemSe(scCombiHipAttackSe[num - 1], 1);
            }
            setCombiHipAttackEffect();
        } else {
            if (quakeType == 1) {
                dQuake_c::m_instance->startShock(plrNo, dQuake_c::TYPE_3, 3, 0, false);
            } else {
                dQuake_c::m_instance->shockMotor(plrNo, dQuake_c::TYPE_4, 0, 0);
            }
        }
    }
}

void daPyMng_c::setCombiHipAttackEffect() {
    SndSceneMgr::sInstance->onPowerImpact();
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (m_quakeTimer[i] != 0 && m_quakeEffectFlag[i] == 0) {
            m_quakeEffectFlag[i] = 1;
            daPlBase_c *player = getPlayer(i);
            if (player != nullptr) {
                if (player->isStatus(daPlBase_c::STATUS_RIDE_YOSHI)) {
                    player = ((dAcPy_c *) player)->getRideYoshi();
                }
                if (player != nullptr) {
                    mVec3_c efPos;
                    efPos.x = player->mPos.x;
                    efPos.y = player->mPos.y;
                    efPos.z = player->mPos.z;
                    mEf::createEffect("Wm_mr_vshipattack", 0, &efPos, 0, 0);
                    efPos.z = 3800.0f;
                    mEf::createEffect("Wm_mr_vshipattack_ind", 0, &efPos, 0, 0);
                    dQuake_c::m_instance->startShock(i, dQuake_c::TYPE_3, 3, 18, false);
                }
            }
        }
    }
}

void daPyMng_c::checkBonusNoCap() {
    mBonusNoCap = FALSE;
    if (getRest(daPyLabel::MARIO) >= MAX_LIVES) {
        mBonusNoCap = TRUE;
    }
}

void daPyMng_c::initYoshiPriority(daPlBase_c *yoshi) {
    bool yoshiOnLayer[PLAYER_COUNT] = { false, false, false, false };
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (m_yoshiID[i] != yoshi->getID()) {
            dAcPy_c *player = (dAcPy_c *) fManager_c::searchBaseByID(m_yoshiID[i]);
            if (player != nullptr) {
                yoshiOnLayer[player->mPlayerLayer] = true;
            }
        }
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (!yoshiOnLayer[i]) {
            yoshi->mPlayerLayer = i;
            setYoshiPriority(yoshi);
            return;
        }
    }
}

void daPyMng_c::setYoshiPriority(daPlBase_c *yoshi) {
    const u8 prevLayer = yoshi->mPlayerLayer;
    yoshi->mPlayerLayer = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (m_yoshiID[i] != yoshi->getID()) {
            dAcPy_c *player = (dAcPy_c *) fManager_c::searchBaseByID(m_yoshiID[i]);
            if (player != nullptr && prevLayer > player->mPlayerLayer) {
                player->mPlayerLayer++;
            }
        }
    }
}

bool daPyMng_c::isEffectStop(int plrNo) {
    if (dInfo_c::m_instance->m_afc) {
        return false;
    }

    dAcPy_c *player = getPlayer(plrNo);
    if (player != nullptr && dActor_c::mExecStop & player->mExecStopMask) {
        return true;
    } else {
        return false;
    }
}

bool daPyMng_c::isAcceptQuake(int plrNo) {
    return checkPlayer(plrNo);
}

bool daPyMng_c::isCreateBalloon(int plrNo) {
    if (getCreateItem(getPlayerType(plrNo)) & CREATE_ITEM_BUBBLE || getRest(getPlayerType(plrNo)) <= 0) {
        return true;
    } else {
        return false;
    }
}

void daPyMng_c::checkCorrectCreateInfo() {
    daPyLabel::Mode_e mode;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (getPlayerType(i) < 0 || getPlayerType(i) >= PLAYER_COUNT) {
            setPlayerType(i, daPyLabel::MARIO);
        }

        mode = getPlayerMode(getPlayerType(i));
        if (mode < 0 || mode >= POWERUP_COUNT) {
            setPlayerMode(getPlayerType(i), daPyLabel::NORMAL);
        }

        if (getCreateItem(getPlayerType(i)) & (CREATE_ITEM_YOSHI | CREATE_ITEM_BUBBLE | CREATE_ITEM_KINOPIO)) {
            // [Bug: This was probably meant to keep only CREATE_ITEM_STAR_POWER,
            // but it masks the power-up instead of the create item flags]
            setCreateItem(getPlayerType(i), mode & CREATE_ITEM_STAR_POWER);
        }

        if (getRest(getPlayerType(i)) < 0 || getRest(getPlayerType(i)) > scRestMax) {
            setRest(getPlayerType(i), 5);
        }
    }

    if (getKinopioMode() < 0 || getKinopioMode() >= POWERUP_COUNT) {
        mKinopioMode = daPyLabel::NORMAL;
    }

    if (getCoinAll() > scCoinMax) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            setCoin(getPlayerType(i), 0);
        }
    }

    if (mScore > scScoreMax) {
        mScore = scScoreMax;
    }
}
