#pragma once

#include <game/SMachine/m_3d.hpp>
#include <game/SMachine/m_vec.hpp>

class dWmSeManager_c {
public:
    enum CourseSelectSeID_e {
        WM_SE_OBJ_GEN_NEW_COURSE = 31,
        WM_SE_OBJ_CS_DOOR_OPEN,
        WM_SE_OBJ_CS_DOOR_OPEN_STRONG,
        WM_SE_OBJ_CS_DOOR_CLOSE,
        WM_SE_OBJ_CS_KINOHOUSE_APP = 37,
        WM_SE_OBJ_CS_KINOHOUSE_DISAPP,
        WM_SE_OBJ_CS_DOKAN = 45,
        WM_SE_OBJ_CS_DOOR_OPEN_PEACH = 49,
        WM_SE_OBJ_CS_DOOR_CLOSE_PEACH,
        WM_SE_BOSS_CS_INTO_SHIRO = 74,
        WM_SE_EMY_CS_ENEMY_BYE = 86,
        WM_SE_EMY_CS_MOVE_W1_KURIBO,
        WM_SE_EMY_CS_MOVE_W2_SANDHALL,
        WM_SE_EMY_CS_MOVE_W3_ICEBROS,
        WM_SE_EMY_CS_MOVE_W4_PUKU,
        WM_SE_EMY_CS_MOVE_W5_PAKKUN,
        WM_SE_EMY_CS_MOVE_W6_KILLER,
        WM_SE_EMY_CS_MOVE_W7_JUGEM,
        WM_SE_EMY_CS_MOVE_W8_BUBBLE_APP,
        WM_SE_EMY_CS_MOVE_W8_BUBBLE_DISAPP,
        WM_SE_INVALID = 121
    };

    int sound(CourseSelectSeID_e id, const mVec3_c &pos, u32);
    int startSound(CourseSelectSeID_e id, const s16 *, const mVec3_c *pos, int, u32);
    void endSound(int id);

    static dWmSeManager_c *m_pInstance;
};
