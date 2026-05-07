#pragma once
#include <game/bases/d_a_player.hpp>
#include <game/bases/d_a_player_demo_manager.hpp>
#include <game/bases/d_player_effect_manager.hpp>
#include <game/bases/d_attention.hpp>
#include <game/bases/d_player_model_manager.hpp>
#include <game/bases/d_a_yoshi.hpp>
#include <game/bases/d_multi_manager.hpp>
#include <constants/game_constants.h>

class daPyMng_c {
public:
    static daYoshi_c *createYoshi(mVec3_c &, int, dAcPy_c *);
    static void initGame();
    static void initStage();
    static void exitStage();
    static void courseIn();
    static void setDefaultParam();
    static mVec3_c getPlayerSetPos(u8 file, u8 gotoNo);
    static int getPlayerCreateAction();
    static bool create(int num, mVec3_c *pos, int createAction, u8 dir);
    static void createCourseInit();

    static void decideCtrlPlrNo();

    static void checkCorrectCreateInfo();
    static void checkBonusNoCap();

    static void changeItemKinopioPlrNo(int &);
    static int getPlayerIndex(PLAYER_TYPE_e); ///< @unofficial
    static dAcPy_c *getPlayer(int);
    static dAcPy_c *getCtrlPlayer(int);
    static daYoshi_c *getYoshi(int);
    static void addScore(int, int);
    static void setHipAttackQuake(int, u8);
    static int getNumInGame();
    static int getItemKinopioNum();
    static dPyMdlMng_c::ModelType_e getCourseInPlayerModelType(u8);
    static void setPlayer(int, dAcPy_c *);
    static bool fn_8005f570(PLAYER_POWERUP_e, int); ///< @unofficial
    static void setCarryOverYoshiInfo(u8 plrNo, u8 yoshiColor, int fruitCount);
    static bool addNum(int);
    static bool decNum(int);
    static bool addRest(int);
    static bool decRest(int);
    static int getEntryNum();
    static bool isEntryNum1() { return getEntryNum() == 1; }
    static void startYoshiBGM();
    static void stopYoshiBGM();
    static void startMissBGM(int plrNo);
    static void startStarBGM();
    static void stopStarBGM();
    static bool isCreateBalloon(int plrNo);
    static int getYoshiColor(u8 plrNo);
    static int getYoshiFruit(u8 plrNo);

    static bool isItemKinopio(int plrNo) {
        bool res = false;
        daPlBase_c *player = getPlayer(plrNo);
        if (player != nullptr && player->isItemKinopio()) {
            res = true;
        }
        return res;
    }

    static int getNum() { return mNum; }
    static bool checkPlayer(u8 plrNo) { return mActPlayerInfo & (1 << plrNo); }
    static int getRest(PLAYER_TYPE_e plrNo) { return mRest[plrNo]; }
    static PLAYER_TYPE_e getPlayerType(int plrNo) { return mPlayerType[plrNo]; }
    static int getPlayerMode(int plrNo) { return mPlayerMode[plrNo]; }

    static int m_playerID[PLAYER_COUNT];
    static int m_yoshiID[PLAYER_COUNT];
    static int mCourseInList[PLAYER_COUNT];
    static int m_yoshiFruit[PLAYER_COUNT];
    static int mPlayerEntry[PLAYER_COUNT];
    static PLAYER_TYPE_e mPlayerType[PLAYER_COUNT];
    static PLAYER_POWERUP_e mPlayerMode[PLAYER_COUNT];
    static u32 mCreateItem[PLAYER_COUNT];
    static int mRest[PLAYER_COUNT];
    static int mCoin[PLAYER_COUNT];
    static int m_quakeTimer[PLAYER_COUNT];
    static u32 m_quakeEffectFlag[PLAYER_COUNT];

    static daPyDemoMng_c mDemoManager;
    static dMultiMng_c mMultiManager;
    static dAttention_c mAttention;
    static dPyEffectMng_c mEffectMng;

    static int mNum;
    static int mScore;
    static u8 mActPlayerInfo;
    static u32 mPauseDisable;
    static int mPauseEnableInfo;
    static u32 mStopTimerInfo;
    static u32 mStopTimerInfoOld;
    static int mQuakeTrigger;
    static int mBgmState;
    static PLAYER_POWERUP_e mKinopioMode;
    static int mKinopioCarryCount;
    static u32 mCtrlPlrNo;
    static s16 m_star_time[PLAYER_COUNT];
    static s16 m_star_count[PLAYER_COUNT];
    static int mBonusNoCap;
    static int mAllBalloon;
    static int mTimeUpPlayerNum;
};
