#pragma once
#include <game/SMachine/m_adj_value.hpp>
#include <game/SMachine/m_vec.hpp>

struct PlayerAccData_s {
    float mDefaultAccel;
    float mNoInputAccel;
    float mTurnNoInputAccel;
    float mTurnAccel;
    float mVerySlowAccel;
    float mSlowAccel;
    float mRunSlowAccel;
    float mMediumAccel;
    float mFastAccel;
};

struct PlayerTurnAcc_s {
    float mNormal;
    float mSakaUp;
    float mSakaDown;
    float mAir;
};

/// @unofficial
struct PlayerAirTurnAcc_s {
    float mNoButton;
    float mStand;
    float mSlowNoDash;
    float mSlowDash;
    float mMedium;
    float mFast;
    float mTurnAround;
};

/// @unofficial
struct sSpeedData {
    float mLowSpeed, mMediumSpeed, mHighSpeed;
    PlayerAccData_s mPowerChangeNormal;
    PlayerAccData_s mPowerChangeIce;
    PlayerAccData_s mPowerChangeLowSlip;
};

class dAcPy_HIO_Speed_c {
public:
    dAcPy_HIO_Speed_c();
    ~dAcPy_HIO_Speed_c();

    sSpeedData mDataNormal;
    sSpeedData mDataStar;

    static sSpeedData sc_player_mame;
    static sSpeedData sc_player_mame_star;
    static sSpeedData sc_player_normal;
    static sSpeedData sc_player_normal_star;
    static const float sc_gravity_data[];
};

struct dAcPy_HIO_Base_c {
    PlayerAirTurnAcc_s mAirPower[2];
    PlayerTurnAcc_s mTurnPowerNormal[2];
    PlayerTurnAcc_s mTurnPowerIce[2];
    PlayerTurnAcc_s mTurnPowerLowSlip[2];
    float mGravityData[2][18];
    float mGravityData2[18];
    float mJumpSpeedValues1[3];
    float mJumpSpeedValues2[4];
};

struct dAcPy_HIO_Pro_c {
    float mFloats[14];
    u16 mValue;
};

struct dAcPy_HIO_Pen_c {
    float mFloats[4];
    u8 mValue;
    float mFloats2[17];
};
