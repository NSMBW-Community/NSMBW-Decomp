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
    static void update();

    static void decideCtrlPlrNo();

    static void checkCorrectCreateInfo();
    static void checkBonusNoCap();

    static bool changeItemKinopioPlrNo(int &);
    static int getPlayerIndex(PLAYER_TYPE_e); ///< @unofficial
    static dAcPy_c *getPlayer(int);
    static daPlBase_c *getCtrlPlayer(int);
    static daYoshi_c *getYoshi(int yoshiNo);
    static int getYoshiNum();
    static daYoshi_c *getYoshiDirectP(int yoshiNo);
    static void addScore(int, int);
    static void setHipAttackQuake(int, u8);
    static void setCombiHipAttackEffect();
    static int getNumInGame();
    static dPyMdlMng_c::ModelType_e getCourseInPlayerModelType(u8);
    static bool fn_8005f4d0(mVec3_c *, PLAYER_POWERUP_e, int); ///< @unofficial
    static void fn_8005f570(PLAYER_POWERUP_e, int); ///< @unofficial
    static bool isPlayerPauseEnable(s8 plrNo);
    static void setPlayer(int, dAcPy_c *);
    static bool setYoshi(daPlBase_c *);
    static void releaseYoshi(daPlBase_c *);
    static void setCarryOverYoshiInfo(u8 plrNo, u8 yoshiColor, int fruitCount);
    static bool addNum(int);
    static bool decNum(int);
    static void addNum();
    static void decNum();
    static bool addRest(int);
    static void addRest(int, int, bool);
    static void incRestAll(bool withSound);
    static int decRest(int);
    static int getEntryNum();
    static bool isEntryNum1() { return getEntryNum() == 1; }
    static bool isEntryNumGt1() { return getEntryNum() > 1; }
    static int getItemKinopioNum();
    static daPlBase_c *getItemKinopio();
    static int getCourseInListPlrNo(int plrNo);
    static int getCoinAll();
    static void incCoin(int plrNo);
    static void setCourseInStarBGM();
    static void startStarBGM();
    static void stopStarBGM();
    static void startMissBGM(int plrNo);
    static void startYoshiBGM();
    static void stopYoshiBGM();
    static int getYoshiColor(u8 plrNo);
    static int getYoshiFruit(u8 plrNo);
    static void checkLastAlivePlayer();
    static void executeLastPlayer();
    static void executeLastAll();
    static bool deleteCullingYoshi();
    static int getScrollNum();
    static u8 getActScrollInfo();
    static void initYoshiPriority(daPlBase_c *yoshi);
    static void setYoshiPriority(daPlBase_c *yoshi);
    static bool isEffectStop(int plrNo);
    static bool isAcceptQuake(int plrNo);
    static bool isCreateBalloon(int plrNo);

    static bool isItemKinopio(int plrNo) {
        bool res = false;
        daPlBase_c *player = getPlayer(plrNo);
        if (player != nullptr && player->isItemKinopio()) {
            res = true;
        }
        return res;
    }

    static int getNum() { return mNum; }
    static u32 plrNoFlag(u8 plrNo) { return (1 << plrNo); }
    static bool checkPlayer(u8 plrNo) { return mActPlayerInfo & plrNoFlag(plrNo); }
    static void setPlayer(u8 plrNo) { mActPlayerInfo |= plrNoFlag(plrNo); }
    static u32 getActPlayerInfo() { return mActPlayerInfo; }
    static int getRest(PLAYER_TYPE_e plrNo) { return mRest[plrNo]; }
    static PLAYER_TYPE_e getPlayerType(int plrNo) { return mPlayerType[plrNo]; }
    static int getPlayerMode(int plrNo) { return mPlayerMode[plrNo]; }
    static int getPlayerEntry(int plrNo) { return mPlayerEntry[plrNo]; }

    static fBaseID_e m_playerID[PLAYER_COUNT];
    static fBaseID_e m_yoshiID[PLAYER_COUNT];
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
    static u32 mCtrlPlrNo;
    static u8 mActPlayerInfo;
    static u8 m_yoshiColor[PLAYER_COUNT];
    static s16 m_star_time[PLAYER_COUNT];
    static s16 m_star_count[PLAYER_COUNT];
    static int mScore;
    static PLAYER_POWERUP_e mKinopioMode;
    static int mTimeUpPlayerNum;
    static int mAllBalloon;
    static int mPauseEnableInfo;
    static u32 mPauseDisable;
    static int mStopTimerInfo;
    static int mStopTimerInfoOld;
    static int mQuakeTrigger;
    static int mBgmState;
    static int mBonusNoCap;
    static int mKinopioCarryCount;
};
