#pragma once

#include <types.h>
#include <revolution/PAD.h>
#include <revolution/KPAD.h>

namespace EGG {

class CoreController {
public:
    virtual void setPosParam(float a, float b) { KPADSetPosParam(mNum, a, b); }
    virtual void setHoriParam(float, float);
    virtual void setDistParam(float, float);
    virtual void setAccParam(float, float);
    virtual bool down(u32) const;
    virtual bool up(u32) const;
    virtual bool downTrigger(u32) const;
    virtual bool upTrigger(u32) const;
    virtual bool downAll(u32) const;
    virtual bool upAll(u32) const;
    virtual void beginFrame(PADStatus *);
    virtual void endFrame();

    void startPatternRumble(const char *, int, bool);

    int mNum;
};

class CoreControllerMgr {
public:
    static void createInstance();

    static u32 sWPADWorkSize;
};

} // namespace EGG
