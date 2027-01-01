#pragma once
#include <game/common/d_actor/d_actor.hpp>

class dScoreMng_c {
public:
    void ScoreSet(mVec3_c &, u32, int, int);
    void ScoreSet(dActor_c *, u32, int, float x = smc_SCORE_X, float y = smc_SCORE_Y);
    void ScoreSet2(mVec3_c &, u32, int);
    void UnKnownScoreSet(dActor_c *, u32, float x = smc_SCORE_X, float y = smc_SCORE_Y);
    void Pl_Score_Set(u32, int, int);

    static dScoreMng_c *getInstance() { return m_instance; }

    static float smc_SCORE_X;
    static float smc_SCORE_Y;

    static dScoreMng_c *m_instance;
};
