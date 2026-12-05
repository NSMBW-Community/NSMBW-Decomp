#pragma once

#include <game/bases/d_wm_enemy.hpp>

class daWmPlayer_c : public dWmDemoActor_c {
public:
    class Sub29C {
        public:
            u32 mUnk00;

            virtual void vf08();
            virtual void vf0C();
            virtual void vf10();
            virtual void vf14();
            virtual void vf18();
            virtual void vf1C();
            virtual void vf20();
            virtual void vf24();
            virtual void vf28();
            virtual void vf2C();
            virtual mVec3_c vf30();
    };

    void setEnemyDieByStar(dWmEnemy_c *);

    static bool checkWalkPlayers();
    static bool isPlayerStarMode();

    u8 mPad1[0x8];
    bool m_18c;
    u8 mPad2[0x9f];
    int m_22c;
    int m_230;
    int m_234;
    u8 mPad4[0x64];
    Sub29C *m_29c;
    u8 mPad5[0x5c];
    bool m_2fc;

    static daWmPlayer_c *ms_instance;
};
