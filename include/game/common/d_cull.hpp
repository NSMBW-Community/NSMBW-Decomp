#pragma once
#include <game/SMachine/m_vec.hpp>

class dLib_CullInfo_c {
public:
    float mOffsetX;
    float mOffsetY;
    float mSizeX;
    float mSizeY;
};

class dLib_CullLimit {
public:
    dLib_CullLimit() {}
    dLib_CullLimit(float t, float b, float l, float r) {
        set(t, b, l, r);
    }

    dLib_CullLimit(const dLib_CullLimit &b) {
        set(b.mTop, b.mBottom, b.mLeft, b.mRight);
    }

    void set(float t, float b, float l, float r) {
        mTop = t;
        mBottom = b;
        mLeft = l;
        mRight = r;
    }

    float mTop;
    float mBottom;
    float mLeft;
    float mRight;
};

class dCull_c {
public:
    static bool CheckDr(const mVec3_c &pos, const dLib_CullInfo_c &cullInfo);

    /// @brief Checks if the actor should be culled due to being outside the screen.
    /// @param pos The actor position.
    /// @param cullInfo The actor's visible bounding box.
    /// @param destroyBound How far off-screen the actor can go before it is culled.
    /// @param areaID The actor's zone ID (unused).
    /// @return Whether the actor should be culled.
    static int CheckEx(const mVec3_c &pos, const dLib_CullInfo_c &cullInfo, const dLib_CullLimit &destroyBound, u8 areaID);
};
