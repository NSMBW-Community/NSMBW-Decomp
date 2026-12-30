#pragma once
#include <types.h>
#include <game/SMachine/m_vec.hpp>
#include <game/common/d_actor/d_a_player_base.hpp>

class daPyDemoMng_c {
public:
    enum Mode_e {
        MODE_0,
        MODE_1,
        MODE_2
    };

    daPyDemoMng_c();
    ~daPyDemoMng_c();

    void init();
    void initStage();
    void initCourseIn();
    void update();
    void setCourseOutList(s8 playerNo);
    void clearDemoNo(s8 playerNo);
    bool checkDemoNo(s8 playerNo);
    void turnNextDemoNo();
    int setGoalDemoList(int playerNo);
    void setDemoMode(daPyDemoMng_c::Mode_e, int);
    void stopBgmGoalDemo();
    int getPoleBelowPlayer(int playerNo);
    int getControlDemoPlayerNum() const;
    int getNextDemoNo();
    void releaseDemoMode(int);
    void copyCourseOutList_to_DemoList();

    void setBossDownPlayerNo(int plNo);
    void setBossDown(daPlBase_c *player) {
        setBossDownPlayerNo(player->getPlrNo());
    }

    int getPlrNo() const { return mPlayerNo; }
    void setPlrNo(int playerNo) { mPlayerNo = playerNo; }
    int get_88() const { return m_88; }
    void inc_88() { m_88++; }

    static daPyDemoMng_c *getInstance() { return mspInstance; }

    char mPad1[0x10];
    u32 mFlags;
    u32 mGoalType;
    char mPad2[0x4];
    int m_1c;
    char mPad3[0x22];
    bool m_42;
    char mPad4[0x2];
    mVec3_c mFireworkPos;
    char mPad5[0x8];
    int m_5c;
    char mPad6[0x10];
    int m_70;
    char mPad7[0xc];
    int mPlayerNo;
    int m_84;
    int m_88;
    u8 mPad8[0x8];
    int m_94;

    static daPyDemoMng_c *mspInstance;
};
