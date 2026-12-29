#pragma once
#include <types.h>

class dPanelObjList_c {
public:
    dPanelObjList_c() {}
    ~dPanelObjList_c() {}

    void setPos(float x, float y, float z);
    void setScaleAngle(float scale, s16 angle);

    u8 mPad1[0x8];
    u16 mPanelNo;
    u8 mPad2[0x1a];
};
