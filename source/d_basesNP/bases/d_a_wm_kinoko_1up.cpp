#include <game/bases/d_a_wm_kinoko.hpp>
#include <game/bases/d_wm_lib.hpp>

ACTOR_PROFILE(WM_KINOKO_1UP, daWmKinoko1Up_c, 0);

daWmKinoko1Up_c::daWmKinoko1Up_c() : mUnk290(0) {}
daWmKinoko1Up_c::~daWmKinoko1Up_c() {}

void daWmKinoko1Up_c::vf_7c() {}
void daWmKinoko1Up_c::vf_78() {}

void daWmKinoko1Up_c::setResNames() {
    static const char *scResAnimNames[ANIM_COUNT] = {
        "cobKinokoAppear",
        "cobKinokoAppear"
    };

    static const char *scResFile = "cobKinoko1up";

    mpResAnimNames = scResAnimNames;
    mpResFileName = scResFile;
}
