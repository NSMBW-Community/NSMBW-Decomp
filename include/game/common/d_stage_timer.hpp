#pragma once
#include <types.h>

class dStageTimer_c {
public:
    virtual ~dStageTimer_c() {}

    void setTimer(short time);

    int mTimeValue;
    u16 mStartTime;
    bool mIsAmbush;
    bool mIsTimerLow;
    bool mIsPaused;

    short convertToIGT() const {
        return (mTimeValue + 4095) >> 12;
    }

    static dStageTimer_c *m_instance;
};
