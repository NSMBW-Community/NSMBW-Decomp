#include <game/bases/d_actor/d_a_wm_kinoko_1up.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

ACTOR_PROFILE(WM_KINOKO_1UP, daWmKinoko1Up_c, 0);

const char *daWmKinoko1Up_c::scResAnimNames[] = {
    "cobKinokoAppear",
    "cobKinokoAppear"
};

const char *daWmKinoko1Up_c::scResFileName = resFileName1up;

daWmKinoko1Up_c::daWmKinoko1Up_c() : mUnk290(0) {}
daWmKinoko1Up_c::~daWmKinoko1Up_c() {}

void daWmKinoko1Up_c::vf_7c() {}
void daWmKinoko1Up_c::vf_78() {}

void daWmKinoko1Up_c::setResNames() {
    mpResAnimNames = scResAnimNames;
    mpResFileName = scResFileName;
}
