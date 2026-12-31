#pragma once

#include <game/common/d_base.hpp>
#include <game/common/d_lytbase.hpp>
#include <game/SMachine/m_effect.hpp>
#include <game/SMachine/m_mtx.hpp>
#include <game/SStandard/state/s_State.hpp>
#include <constants/game_constants.h>
#include <lib/nw4r/lyt.h>

struct mArea_c {
    float mTop, mBottom, mLeft, mRight;
};

class dGameDisplay_c : public dBase_c {
    /// @brief The picture panes used in the layout.
    enum P_PANE_e {
        P_collectOff_00,
        P_collection_00,
        P_collectOff_01,
        P_collection_01,
        P_collectOff_02,
        P_collection_02,
        P_marioIcon_00,
        P_luijiIcon_00,
        P_kinoB_00,
        P_kinoY_00,
        P_COUNT
    };

    /// @brief The text boxes used in the layout.
    enum T_PANE_e {
        T_left_00,
        T_x_01,
        T_left_01,
        T_x_02,
        T_left_02,
        T_x_03,
        T_left_03,
        T_x_04,
        T_coin_00,
        T_time_00,
        T_score_00,
        T_COUNT
    };

    /// @brief The null panes used in the layout.
    enum N_PANE_e {
        N_otasukeInfo_00,
        N_otasukeChu_00,
        N_left_00,
        N_coin_00,
        N_collection_00,
        N_score_00,
        N_areaZanki_00,
        N_areaCoin_00,
        N_areaScore_00,
        N_marioIcon_00,
        N_luigiIcon_00,
        N_kinoB_00,
        N_kinoY_00,
        N_coin_01,
        N_time_00,
        N_proportionL_00,
        N_proportionR_00,
        N_coin1st_00,
        N_coin2nd_00,
        N_coin3rd_00,
        N_COUNT
    };

    enum LaybyArea_e {
        LAYBY_AREA_ZANKI,
        LAYBY_AREA_COIN,
        LAYBY_AREA_SCORE,
        LAYBY_AREA_COUNT
    };

public:
    dGameDisplay_c();

    virtual int create();
    virtual int execute();
    virtual int doDelete();
    virtual int draw();
    virtual ~dGameDisplay_c();

    void setCoinNum(int);
    void setCollect();
    void setPlayNum(int *);
    void setScore(int);
    void setTime(int);

private:
    void AlphaEnterAndExit();
    void AreaCheck();
    void AreaSetup(int, int);
    bool createLayout();
    void Effect1UP(int);
    void EffectCollectionCoinClear();
    void EffectCollectionCoinGet(int);
    void GrayColorSet(int);
    bool NormalSettle();
    bool OtasukeSettle();
    void OtehonPosChange();
    void RestCoinAnimeCheck();
    void RestCoinAnimeSetup();
    void RestDispSetup();
    void ReturnGrayColorSet(int);
    void AlphaLaybySetup();

    const sStateIDIf_c *getState() { return mStateMgr.getStateID(); }

    LytBase_c mLayout;
    mEf::levelEffect_c mEffect;

    GXColorS10 mColorBackupIcon[PLAYER_COUNT];
    GXColorS10 mColorBackupNum[PLAYER_COUNT];
    GXColorS10 mColorBackupX[PLAYER_COUNT];

    sFStateMgr_c<dGameDisplay_c, sStateMethodUsr_FI_c> mStateMgr;

    STATE_FUNC_DECLARE(dGameDisplay_c, ProcGoalEnd);
    STATE_FUNC_DECLARE(dGameDisplay_c, ProcGoalSettleUp);
    STATE_FUNC_DECLARE(dGameDisplay_c, ProcMainGame);
    STATE_FUNC_DECLARE(dGameDisplay_c, ProcMainPause);

    int mPrevRemLives[PLAYER_COUNT];
    int mPrevCoins;
    int mPrevTime;
    u32 m_3e4;
    int mPrevScore;
    int m_3ec[STAR_COIN_COUNT];
    u32 m_3f8;
    u32 m_3fc;
    int mTimer;
    int m_404;
    int m_408;
    u32 m_40c;
    u32 m_410;
    int m_414;
    int mAreaAlpha[LAYBY_AREA_COUNT];

    u32 m1UpEffectCooldown[PLAYER_COUNT];

    int mScoreUpdateTimer;
    int m_438;
    u32 m_43c;
    int m_440;
    u32 m_444;

    bool mIsOtasuke;
    bool m_449;
    bool m_44a;
    bool mHasLoadedLayout;
    bool m_44c;
    bool mLaybyAreaActive[3];
    bool m_450;
    bool m_451;
    bool m_452;
    bool m_453;
    bool mIsGray[PLAYER_COUNT];
    mArea_c mLaybyAreas[LAYBY_AREA_COUNT];
    u8 mPad[0x8];

    nw4r::lyt::Pane *mpRootPane; ///< The root pane of the view.

    nw4r::lyt::Picture *mpPicturePanes[P_COUNT]; ///< The picture panes of the view.
    LytTextBox_c *mpTextBoxes[T_COUNT]; ///< The textboxes of the view.
    nw4r::lyt::Pane *mpNullPanes[N_COUNT]; ///< The null panes of the view.

    float m_538;
    float m_53c;
    float m_540;

    mVec3_c mOffsetProportionL;
    mVec3_c mOffsetProportionR;
    mVec3_c mOffsetOtasukeChu;
    mVec3_c mOffsetAreaZanki;
    mVec3_c mOffsetOtasukeInfo;
    mVec3_c mOffsetAreaCoin;
    mVec3_c mOffsetAreaScore;
    mVec3_c mOffsetTime;

public:
    static dGameDisplay_c *m_instance;
    static const int c_COINNUM_DIGIT;
    static const int c_PLAYNUM_DIGIT;
    static const int c_TIME_DIGIT;
    static const int c_SCORE_DIGIT;
};
