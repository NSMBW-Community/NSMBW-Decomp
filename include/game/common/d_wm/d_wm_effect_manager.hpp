#pragma once

#include <game/SMachine/m_3d/smdl.hpp>
#include <game/SMachine/m_vec.hpp>

class dWmEffectManager_c {
public:
    enum CourseSelectEffectID_e {
        WM_EFFECT_ENEMY_DEATH = 0xe,
        WM_EFFECT_POINT_LIGHT = 0x21,
        WM_EFFECT_KINOKO_HOUSE = 0x26,
        WM_EFFECT_EVENT_SMOKE = 0x29,
    };

    int createEffect(CourseSelectEffectID_e, const m3d::smdl_c *, const char *, const mAng3_c *, const mVec3_c *);
    int createEffect(CourseSelectEffectID_e, const mVec3_c &, const mAng3_c *, const mVec3_c *);
    void endEffect(int);

    static dWmEffectManager_c *getInstance() { return m_pInstance; }

    static dWmEffectManager_c *m_pInstance;
};
