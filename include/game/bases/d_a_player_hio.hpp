#pragma once

#include <game/mLib/m_vec.hpp>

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
};
