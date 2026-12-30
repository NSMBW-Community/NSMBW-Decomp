#include <game/bases/d_actor/d_a_wm_kinoko_red.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

ACTOR_PROFILE(WM_KINOKO_RED, daWmKinokoRed_c, 0);

const char *daWmKinokoRed_c::scResAnimNames[] = {
    "cobKinokoAppear",
    "cobKinokoAppear"
};

const char *daWmKinokoRed_c::scResFileName = resFileNameRed;

daWmKinokoRed_c::daWmKinokoRed_c() {}
daWmKinokoRed_c::~daWmKinokoRed_c() {}

void daWmKinokoRed_c::vf_7c() {}
void daWmKinokoRed_c::vf_78() {}

void daWmKinokoRed_c::setResNames() {
    mpResAnimNames = scResAnimNames;
    mpResFileName = scResFileName;
}
