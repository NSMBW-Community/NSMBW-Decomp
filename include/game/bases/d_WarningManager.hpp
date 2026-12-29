#pragma once

#include <types.h>

class dWarningManager_c {
public:
    void AllWarningEnd(bool);
    void setError(int errorID) {
        m_b8f = true;
        mErrorID = errorID;
    }
    static void CreateWarningManager();

    static dWarningManager_c *getInstance() { return m_instance; }

    static void addWarningForbid() { m_WarningForbid++; }
    static void subWarningForbid() {
        if (m_WarningForbid > 0) {
            m_WarningForbid--;
        }
    }
    static bool isWarning() { return m_Created && m_WarningCheck; }

    u8 mPad1[0xb00];
    int m_b00;
    u8 mPad2[0x5];
    bool m_b09;
    u8 mPad3[0x46];
    int mErrorID;
    u8 mPad4[0x3b];
    bool m_b8f;

    static bool m_Created;
    static bool m_WarningCheck;
    static int m_WarningForbid;
    static dWarningManager_c *m_instance;
};
