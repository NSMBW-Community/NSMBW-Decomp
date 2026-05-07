#include <game/bases/d_a_player_manager.hpp>
#include <game/bases/d_cd.hpp>
#include <game/bases/d_game_com.hpp>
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

const float l_start_pos_ofs[][3] = {
    { 0.0f, -16.0f, 8.0f },
    { 0.0f, -16.0f, 8.0f },
    { 16.0f, -16.0f, 0.0f },
    { 16.0f, -32.0f, 0.0f },
    { 16.0f, -16.0f, 0.0f },
    // TODO
};

daYoshi_c *daPyMng_c::createYoshi(mVec3_c &pos, int color, dAcPy_c *player) {
    if (player == nullptr) {
        u32 param = ACTOR_PARAM_GEN(daYoshi_c, Color, color);
        param |= 0x10000;
        return (daYoshi_c *) dActor_c::construct(fProf::YOSHI, param, &pos, nullptr, 0);
    }

    u32 param = 0;
    param |= ACTOR_PARAM_GEN(daYoshi_c, Direction, ACTOR_PARAM_EXTERNAL(dAcPy_c, player->mParam, Direction));
    param |= ACTOR_PARAM_GEN(daYoshi_c, Color, color);
    daYoshi_c *yoshi = (daYoshi_c *) dActor_c::construct(fProf::YOSHI, param, &pos, nullptr, 0);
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

void daPyMng_c::exitStage() {}

void daPyMng_c::courseIn() {
    createCourseInit();
    mPauseDisable = false;
    daPyDemoMng_c::mspInstance->initCourseIn();
}

void daPyMng_c::setDefaultParam() {
    int pTypes[4];
    for (int i = 0; i < PLAYER_COUNT; i++) {
        pTypes[i] = getPlayerType(i);
    }
    mRest[pTypes[0]] = 5;
    mCoin[pTypes[0]] = 0;
    mRest[pTypes[1]] = 5;
    mCoin[pTypes[1]] = 0;
    mRest[pTypes[2]] = 5;
    mCoin[pTypes[2]] = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        m_playerID[i] = 0;
    }
    for (int i = 0; i < PLAYER_COUNT; i++) {
        m_yoshiID[i] = 0;
    }
    mRest[pTypes[3]] = 5;
    mCoin[pTypes[3]] = 0;
    mScore = 0;
}

mVec3_c daPyMng_c::getPlayerSetPos(u8 file, u8 gotoNo) {
    dCdFile_c *f = dCd_c::m_instance->getFileP(file);
    sNextGotoData *ngt = f->getNextGotoP(gotoNo);

    mVec3_c res(ngt->mX, -(float) ngt->mY, 0.0f);

    int flags = ngt->mFlags;
    int type = ngt->mType;

    float offsX = l_start_pos_ofs[type][0];
    float offsY = l_start_pos_ofs[type][1];
    res.x += offsX;
    res.y += offsY;

    if ((flags & BIT_FLAG(6)) == 0) {
        res.x += l_start_pos_ofs[type][2];
    }
    return res;
}

typedef dCdFile_c *(dCd_c::*GetFilePFunc)(int);
void dummy() {
    GetFilePFunc dummy = &dCd_c::getFileP;
}

int daPyMng_c::getPlayerCreateAction() {
    dCdFile_c *f = dCd_c::m_instance->getFileP(dScStage_c::m_instance->mCurrFile);
    sNextGotoData *ngt = f->getNextGotoP(dScStage_c::m_instance->mCurrGotoNo);

    return ngt->mType;
}

bool daPyMng_c::create(int num, mVec3_c *pos, int createAction, u8 dir) {
    if (mPlayerEntry[num]) {
        u32 param = 0;
        param |= ACTOR_PARAM_GEN(dAcPy_c, CreateAction, createAction);
        param |= ACTOR_PARAM_GEN(dAcPy_c, PlayerNo, num);
        param |= ACTOR_PARAM_GEN(dAcPy_c, Direction, dir);
        dActor_c::construct(fProf::PLAYER, param, pos, nullptr, 0);
        return true;
    }
    return false;
}

void daPyMng_c::createCourseInit() {
    dScStage_c *stage = dScStage_c::getInstance();
    NextGotoType_e playerCreateAction = (NextGotoType_e) (getPlayerCreateAction() & 0xff);

    if (playerCreateAction != NEXT_GOTO_TYPE_LEVEL_ENTRANCE && playerCreateAction != NEXT_GOTO_TYPE_1 && playerCreateAction != NEXT_GOTO_TYPE_BOSS) {
        daPyDemoMng_c::mspInstance->fn_8005d280();
        mVec3_c v = getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
        u8 dir = (v.x <= dGameCom::getDispCenterX()) ? DIR_LR_R : DIR_LR_L;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            create(i, &v, playerCreateAction, dir);
        }
        return;
    }

    daPyDemoMng_c::mspInstance->init();
    decideCtrlPlrNo();

    if (dScStage_c::m_isStaffCredit) {
        static const float staffOffsetX[] = { -184.0f, 200.0f, -208.0f, 224.0f };
        static const float staffOffsetY[] = { -48.0f, -48.0f, 0.0f, 0.0f };
        mVec3_c v = getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
        v.x = 504.0f;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            mVec3_c pos;
            pos.x = v.x + staffOffsetX[i];
            pos.y = v.y + staffOffsetY[i];
            pos.z = v.z;
            u8 dir = (staffOffsetX[i] < 0.0f) ? 0 : 1;
            create(i, &pos, playerCreateAction, dir);
        }
        return;
    }

    mVec3_c v = getPlayerSetPos(stage->mCurrFile, stage->mCurrGotoNo);
    dCdFile_c *file = dCd_c::m_instance->getFileP(stage->mCurrFile);
    u8 isAmbush = file->mpOptions->mIsAmbush;
    if (dScStage_c::m_isCourseIn && dInfo_c::m_instance->m_af4 >= 0) {
        v = nw4r::math::VEC3(dInfo_c::m_instance->mCyuukan.mPlayerSetPos);
        isAmbush = dInfo_c::m_instance->mCyuukan.mAmbushType & 1;
    }

    int sortedIndices[PLAYER_COUNT] = { -1, -1, -1, -1 };
    float randVals[PLAYER_COUNT];
    if (dScStage_c::m_gameMode == dInfo_c::GAME_MODE_TITLE) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            sortedIndices[i] = i;
        }
    } else {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            randVals[i] = dGameCom::rnd() + 0.1f;
        }

        int pos = 0;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            float val = randVals[i];

            for (int j = 0; j < PLAYER_COUNT; j++) {
                if (sortedIndices[j] == -1) {
                    pos = j;
                    break;
                } else if (val < randVals[sortedIndices[j]]) {
                    pos = j;
                    break;
                }
            }

            for (int j = PLAYER_COUNT - 1; j > pos; j--) {
                sortedIndices[j] = sortedIndices[j - 1];
            }

            sortedIndices[pos] = i;
        }
    }

    int playerCount = 0;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (mPlayerEntry[i] && !isCreateBalloon(i)) {
            playerCount++;
        }
    }

    if (!isAmbush) {
        v.x += (playerCount - 1) * 12.0f;
    } else {
        v.x -= (playerCount - 1) * 12.0f;
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (sortedIndices[i] != -1) {
            if (create(sortedIndices[i], &v, playerCreateAction, isAmbush) && !isCreateBalloon(sortedIndices[i])) {
                if (!isAmbush) {
                    v.x -= 24.0f;
                } else {
                    v.x += 24.0f;
                }
            }
        }
    }
}
