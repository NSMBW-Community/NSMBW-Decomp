#pragma once

#include <game/common/d_actor/d_actor.hpp>

class dEnCombo_c {
public:
    /// @unofficial
    enum COMBO_TYPE_e {
        COMBO_NONE,
        COMBO_REGULAR,
        COMBO_SHORT
    };

    dEnCombo_c(COMBO_TYPE_e type) : mType(type) {}

    int getComboScore(int);
    int getQuakeScore(int) const;
    int getDamageScore() const;

    int getFumiScore(dActor_c *actor) { return getComboScore(calcPlFumiCnt(actor)); }
    int getStarScore(dActor_c *actor) { return getComboScore(calcPlStarCnt(actor)); }

    static int calcPlStarCnt(dActor_c *actor);
    static int calcPlComboCnt(dActor_c *actor);
    static int calcPlFumiCnt(dActor_c *actor);

    COMBO_TYPE_e mType;
};
