#pragma once
#include <game/SMachine/m_vec.hpp>

class dBg_c {
    class dBg_autoScroll_c {
    public:
        dBg_autoScroll_c() {}
        ~dBg_autoScroll_c() {}

        mVec3_c mPos;
        float m_0c;
        float m_10;
        u8 m_14, m_15, m_16, m_17;
        u8 m_18;
        bool m_19;
        bool mActive;
    };

public:
    u8 mPad1[0x8fe64];
    float mZoneLeft;
    float mZoneRight;
    float mZoneTop;
    float mZoneBottom;
    u8 mPad2[0x2c];
    float mLoopOffset;
    u8 mPad3[0x4];
    float mPrevScreenLeft;
    float mPrevScreenTop;
    u8 mPad32[0x14];
    float mLiquidHeight;
    u8 mPad4[0x144];
    float mDispScale;
    float m_8ffa8;
    float mPrevDispScale;
    u8 mPad5[0x61];
    u8 m_90009;
    u8 mPad6[0x30];
    dBg_autoScroll_c mAutoscrolls[2];
    u8 mPad7[0x1a];
    u8 m_9008e;
    u8 mPad8[0x4];
    mVec3_c mZoomPos;
    float mZoomWeight;
    u8 mZoomRelated;
    u8 m_900a5;

    void setZoomPos(mVec3_c pos) { mZoomPos = pos; }

    float getLiquidHeight() const { return mLiquidHeight; }

    void setWaterInWave(float x, float y, u8 type);
    float getLeftLimit();
    float getRightLimit();

    bool CoinGetBitCheck(u16 x, u16 y, int layer);
    void CoinGetBitSet(u16 x, u16 y, int layer);

    float getDispScale() { return mDispScale; }
    float getPrevDispScale() { return mPrevDispScale; }

    float getZoneTop() const { return mZoneTop; }
    float getZoneBottom() const { return mZoneBottom; }
    float getZoneLeft() const { return mZoneLeft; }
    float getZoneRight() const { return mZoneRight; }

    static dBg_c *m_bg_p;
};
