#pragma once
#include <types.h>

class PauseManager_c {
public:
    void setPauseEnable(bool enable);

    u8 mPad[0x1D];
    u8 mDisablePause;

    static bool m_OtasukeAfter;
    static PauseManager_c *m_instance;
};
