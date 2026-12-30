#include <game/bases/d_actor/d_a_wm_map.hpp>
#include <game/wm_support/d_cs_seq_mng.hpp>
#include <game/bases/d_actor/d_a_wm_dokan.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

ACTOR_PROFILE(WM_DOKAN, daWmDokan_c, 0);

daWmDokan_c::daWmDokan_c() {}
daWmDokan_c::~daWmDokan_c() {}

int daWmDokan_c::create() {
    mClipSphere.set(mPos, 80.0f);
    return SUCCEEDED;
}

int daWmDokan_c::execute() {
    demoExecute(dCsSeqMng_c::ms_instance->GetCutName(), dCsSeqMng_c::ms_instance->m_164);
    daWmMap_c::m_instance->GetNodePos(mResNodeIdx, mPos);
    return SUCCEEDED;
}

int daWmDokan_c::draw() {
    return SUCCEEDED;
}

int daWmDokan_c::doDelete() {
    return SUCCEEDED;
}

void daWmDokan_c::demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) {
    if (cutsceneCommandId != dWmDemo::CUTSCENE_CMD_NONE) {
        mIsCutEnd = true;
    }
}
