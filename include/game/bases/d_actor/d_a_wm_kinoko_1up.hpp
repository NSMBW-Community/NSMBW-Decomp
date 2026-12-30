#pragma once
#include <game/bases/d_actor/d_a_wm_kinoko_base.hpp>

char resFileName1up[] = "cobKinoko1up"; // [required for matching]

/// @brief The 1UP Toad House world map actor.
/// @ingroup bases
/// @paramtable
class daWmKinoko1Up_c : public daWmKinokoBase_c {
public:
    daWmKinoko1Up_c(); ///< @copydoc daWmKinokoBase_c::daWmKinokoBase_c
    ~daWmKinoko1Up_c(); ///< @copydoc daWmKinokoBase_c::~daWmKinokoBase_c

    virtual void vf_78() override;
    virtual void vf_7c() override;

    virtual void setResNames() override;
    virtual const char *getNodeName() override { return "cobKinoko1up"; }

    u32 mUnk290; ///< @unused

    static const char *scResAnimNames[ANIM_COUNT]; ///< The animation names. @hideinitializer
    static const char *scResFileName; ///< The resource file name.
};
