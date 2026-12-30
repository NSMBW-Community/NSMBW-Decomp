#include <game/bases/d_actor/d_a_wm_kinoko_star.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

ACTOR_PROFILE(WM_KINOKO_STAR, daWmKinokoStar_c, 0);

const char *daWmKinokoStar_c::scResAnimNames[] = {
    "cobKinokoAppear",
    "cobKinokoAppear"
};

const char *daWmKinokoStar_c::scResFileName = resFileNameStar;

daWmKinokoStar_c::daWmKinokoStar_c() : mUnk290(0) {}
daWmKinokoStar_c::~daWmKinokoStar_c() {}

void daWmKinokoStar_c::vf_7c() {}
void daWmKinokoStar_c::vf_78() {}

void daWmKinokoStar_c::setResNames() {
    mpResAnimNames = scResAnimNames;
    mpResFileName = scResFileName;
}
