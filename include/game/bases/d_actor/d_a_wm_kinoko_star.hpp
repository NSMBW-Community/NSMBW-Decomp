#pragma once
#include <game/bases/d_actor/d_a_wm_kinoko_base.hpp>

char resFileNameStar[] = "cobKinokoStar"; // [required for matching]

/// @brief The Star Toad House world map actor.
/// @ingroup bases
/// @paramtable
class daWmKinokoStar_c : public daWmKinokoBase_c {
public:
    daWmKinokoStar_c(); ///< @copydoc daWmKinokoBase_c::daWmKinokoBase_c
    ~daWmKinokoStar_c(); ///< @copydoc daWmKinokoBase_c::~daWmKinokoBase_c

    virtual void vf_78() override;
    virtual void vf_7c() override;

    virtual void setResNames() override;
    virtual const char *getNodeName() override { return "cobKinokoStar"; }

    u32 mUnk290; ///< @unused

    static const char *scResAnimNames[ANIM_COUNT]; ///< The animation names. @hideinitializer
    static const char *scResFileName; ///< The resource file name.
};
