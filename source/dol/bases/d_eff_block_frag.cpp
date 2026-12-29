#include <game/bases/d_game_com.hpp>
#include <game/bases/d_eff_block_frag.hpp>

struct MoveData_s {
    float mOfsX;
    float mOfsY;
    struct {
        float x;
        float y;
    } mSpeed[4];
};

const MoveData_s l_MoveData_normal_1[4] = {
    {
        -4.0f, 0.0f,
        2.5f, 0.5f,
        -2.5f, 0.5f,
        -1.0f, 2.5f,
        -1.0f, 1.0f
    },
    {
        4.0f, 0.0f,
        3.0f, 1.5f,
        -3.0f, 1.5f,
        1.0f, 2.5f,
        1.0f, 1.0f
    },
    {
        -4.0f, 0.0f,
        3.0f, 1.5f,
        -3.0f, 1.5f,
        -1.5f, 3.0f,
        -1.5f, 1.5f
    },
    {
        4.0f, 6.75f,
        2.5f, 0.5f,
        -2.5f, 0.5f,
        0.5f, 1.5f,
        1.5f, 1.5
     }
};

const MoveData_s l_MoveData_normal_2[4] = {
    {
        0.0f, 0.0f,
        2.5f, 0.5f,
        -2.5f, 0.5f,
        -1.0f, 2.5f,
        -1.0f, 1.0f
    },
    {
        -4.0f, 3.375f,
        3.0f, 1.5f,
        -3.0f, 1.5f,
        1.0f, 2.5f,
        1.0f, 1.0f
    },
    {
        4.0f, 3.75f,
        3.0f, 1.5f,
        -3.0f, 1.5f,
        -1.5f, 3.0f,
        -1.5f, 1.5f
    },
    {
        0.0f, 6.75f,
        2.5f, 0.5f,
        -2.5f, 0.5f,
        0.5f, 1.5f,
        1.5f, 1.5
     }
};

const MoveData_s l_MoveData_large_1[4] = {
    {
        -4.0f, 0.0f,
        6.0f, 1.0f,
        -6.0f, 1.0f,
        -1.0f, 2.5f,
        -1.0f, 1.0f
    },
    {
        4.0f, 0.0f,
        5.0f, 3.0f,
        -5.0f, 3.0f,
        1.0f, 2.5f,
        1.0f, 1.0f
    },
    {
        -4.0f, 6.75f,
        6.0f, 3.0f,
        -6.0f, 3.0f,
        -1.5f, 3.0f,
        -1.5f, 1.5f
    },
    {
        4.0f, 6.75f,
        3.0f, 1.0f,
        -3.0f, 1.0f,
        0.5f, 1.5f,
        1.5f, 1.5
     }
};

const MoveData_s l_MoveData_large_2[4] = {
    {
        0.0f, 0.0f,
        6.0f, 1.0f,
        -6.0f, 1.0f,
        -1.0f, 2.5f,
        -1.0f, 1.0f
    },
    {
        -4.0f, 3.375f,
        5.0f, 3.0f,
        -5.0f, 3.0f,
        1.0f, 2.5f,
        1.0f, 1.0f
    },
    {
        4.0f, 3.75f,
        6.0f, 3.0f,
        -6.0f, 3.0f,
        -3.0f, 3.0f,
        -1.5f, 3.0f
    },
    {
        0.0f, 6.75f,
        3.0f, 1.0f,
        -3.0f, 1.0f,
        0.5f, 1.5f,
        1.5f, 3.0
     }
};

const u16 l_panel_no[] = {
    64, 65, 66, 64,
    76, 77, 78, 76,
    73, 74, 75, 73,
    67, 68, 69, 67,
    70, 71, 72, 70,
    80, 81, 82, 80,
    70, 71, 72, 70,
    79, 79, 79, 79,
    672, 673, 674, 672
};

const MoveData_s *l_hahenData_p[] = {
    l_MoveData_normal_1,
    l_MoveData_normal_2,
    l_MoveData_large_1,
    l_MoveData_large_2
};

void dEffBlockFrag_c::create() {
    u32 panelType = (mParam >> 8) & 0xf;
    if (panelType >= 9) {
        panelType = 0;
    }

    mType = panelType;
    mSomeTimer = 0;
    mAccelY = -0.1875f;
    mSpeedMax.set(0.0f, -4.0f, 0.0f);
    mAngle.set(0, 0, 0);
    mScale.set(1.0f, 1.0f, 1.0f);

    dEffActorMng_c::m_instance->mActiveEffects++;
    if (dEffActorMng_c::m_instance->mActiveEffects >= 16) {
        mDecayTimer = 64;
        mFragCount = 2;
    } else if (dEffActorMng_c::m_instance->mActiveEffects >= 12) {
        mDecayTimer = 96;
        mFragCount = 3;
    } else {
        mDecayTimer = 128;
        mFragCount = 4;
    }

    u8 type = 0;
    if (dGameCom::rndInt(0x8000) & 1) {
        type = 1;
    }
    const MoveData_s *data = l_hahenData_p[type];

    u32 direction = mParam & 3;
    mPos.z = 5500.0f;

    HahenData_s *hahenData = mHahenData;
    int panelIdx = panelType * 4;

    for (int i = 0; i < mFragCount; i++) {
        hahenData->mPos = mPos;
        hahenData->mPos.x -= 8.0f;
        hahenData->mPos.y += 8.0f;
        hahenData->mPos.x += data->mOfsX;
        hahenData->mPos.y += data->mOfsY;

        if (direction == 0) {
            hahenData->mSpeed.x = data->mSpeed[0].x;
            hahenData->mSpeed.y = data->mSpeed[0].y;
        } else if (direction == 1) {
            hahenData->mSpeed.x = data->mSpeed[1].x;
            hahenData->mSpeed.y = data->mSpeed[1].y;
        } else if (direction == 2) {
            hahenData->mSpeed.x = data->mSpeed[2].x;
            hahenData->mSpeed.y = data->mSpeed[2].y + 0.8f;
        } else if (direction == 3) {
            hahenData->mSpeed.x = data->mSpeed[3].x;
            hahenData->mSpeed.y = data->mSpeed[3].y;
        }
        if (dGameCom::rndInt(0x8000) & 1) {
            hahenData->mSpeed.x += dGameCom::rndF(0.5f);
        } else {
            hahenData->mSpeed.x -= dGameCom::rndF(0.5f);
        }
        hahenData->mSpeed.y += dGameCom::rndF(1.0f);
        hahenData->mSpeed.z = 0.0f;
        hahenData->m_19 = (i & 1) * 2;

        mBgRef[i] = dBg_c::m_bg_p;
        dBg_c *bg = (dBg_c *) mBgRef[i].get();
        bg->getPanelObjMgr(0)->addPanelObjList(&mPanelObjList[i]);

        mPanelObjList[i].mPanelNo = l_panel_no[panelIdx];
        mPanelObjList[i].setPos(hahenData->mPos.x, -hahenData->mPos.y, mPos.z);

        panelIdx++;
        hahenData++;
        data++;
    }
}

void dEffBlockFrag_c::execute() {
    if (mDecayTimer != 0) {
        mDecayTimer--;
    }
    if (mDecayTimer == 0) {
        mDeleteRequested = TRUE;
        return;
    }

    HahenData_s *hahenData = mHahenData;
    mAngle.y += 0x800;
    mSomeTimer = (mSomeTimer + 1) & 7;
    for (int i = 0; i < mFragCount; i++) {
        mPos = hahenData->mPos;
        mSpeed = hahenData->mSpeed;
        calcSpeedY();
        int val = (mParam >> 4) & 1;
        mVec3_c speed = mSpeed;
        if (val != 0) {
            speed *= 0.5f;
        }
        posMove(speed);
        hahenData->mSpeed = mSpeed;
        hahenData->mPos = mPos;
        mPanelObjList[i].setPos(hahenData->mPos.x, -hahenData->mPos.y, mPos.z);
        mPanelObjList[i].setScaleAngle(mScale.x, mAngle.y);
        if (mSomeTimer == 0) {
            hahenData->m_19 = (hahenData->m_19 + 1) & 3;
        }

        hahenData++;
    }
}

void dEffBlockFrag_c::draw() {}

void dEffBlockFrag_c::doDelete() {
    for (int i = 0; i < mFragCount; i++) {
        dBg_c *bg = (dBg_c *) mBgRef[i].get();
        if (bg != nullptr) {
            bg->getPanelObjMgr(0)->removePanelObjList(&mPanelObjList[i]);
        }
    }
    dEffActorMng_c::m_instance->mActiveEffects--;
}
