#pragma once
#include <game/bases/d_actor/d_a_wm_kinoko_base.hpp>

char resFileNameRed[] = "cobKinokoRed"; // [required for matching]

/// @brief The Red Toad House world map actor.
/// @ingroup bases
/// @paramtable
class daWmKinokoRed_c : public daWmKinokoBase_c {
public:
    daWmKinokoRed_c(); ///< @copydoc daWmKinokoBase_c::daWmKinokoBase_c
    ~daWmKinokoRed_c(); ///< @copydoc daWmKinokoBase_c::~daWmKinokoBase_c

    virtual void vf_78() override;
    virtual void vf_7c() override;

    virtual void setResNames() override;
    virtual const char *getNodeName() override { return "cobKinokoRed"; }

    static const char *scResAnimNames[ANIM_COUNT]; ///< The animation names. @hideinitializer
    static const char *scResFileName; ///< The resource file name.
};
