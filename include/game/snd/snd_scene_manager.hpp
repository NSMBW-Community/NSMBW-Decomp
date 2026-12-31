#pragma once
#include <types.h>

class SndSceneMgr {
public:
    enum ESnd_GameState {
        GAME_STATE_0 = BIT_FLAG(0),
        GAME_STATE_2 = BIT_FLAG(2),
        GAME_STATE_9 = BIT_FLAG(9),
        GAME_STATE_10 = BIT_FLAG(10),
        GAME_STATE_11 = BIT_FLAG(11),
    };

    enum ESnd_GameFx {};

    enum ESnd_Scene {
        SCENE_0,
        SCENE_1
    };

    void startMiss();
    void moveMissFin();
    void onGameStateBit(ESnd_GameState bit);
    void offGameStateBit(ESnd_GameState bit);
    void setFxMode(ESnd_GameFx mode);
    void onPowerImpact();

    u8 mPad1[0x10];
    int m_10;
    int m_14;

    static SndSceneMgr *sInstance;
};
