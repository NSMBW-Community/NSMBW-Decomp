#include <game/bases/d_actor/d_a_wm_sink_ship.hpp>
#include <game/bases/d_actor/d_a_wm_map.hpp>
#include <game/wm_support/d_cs_seq_mng.hpp>
#include <game/common/d_res_mng.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

ACTOR_PROFILE(WM_SINKSHIP, daWmSinkShip_c, 0);

daWmSinkShip_c::daWmSinkShip_c() {}
daWmSinkShip_c::~daWmSinkShip_c() {}

int daWmSinkShip_c::create() {
    createModel();

    mClipSphere.set(mPos, 100.0f);
    calcModel();

    return SUCCEEDED;
}

int daWmSinkShip_c::execute() {
    dCsSeqMng_c *csSeqMng = dCsSeqMng_c::ms_instance;
    demoExecute(csSeqMng->GetCutName(), csSeqMng->m_164);

    daWmMap_c::m_instance->GetNodePos(mResNodeIdx, mPos);
    calcModel();

    return SUCCEEDED;
}

int daWmSinkShip_c::draw() {
    mModel.entry();
    return SUCCEEDED;
}

int daWmSinkShip_c::doDelete() {
    return SUCCEEDED;
}

void daWmSinkShip_c::createModel() {
    mAllocator.createFrmHeap();
    nw4r::g3d::ResFile resFile = nw4r::g3d::ResFile(dResMng_c::m_instance->getRes("cobSunkenShip", "g3d/model.brres"));

    nw4r::g3d::ResMdl resMdl = resFile.GetResMdl("cobSunkenShip");
    mModel.create(resMdl, &mAllocator, nw4r::g3d::ScnMdl::BUFFER_RESMATMISC);
    dWmActor_c::setSoftLight_MapObj(mModel);

    mAllocator.adjustFrmHeap();
}

void daWmSinkShip_c::calcModel() {
    mVec3_c pos = mPos;
    mAng3_c angle = mAngle;
    mMatrix.trans(pos);
    mMatrix.ZXYrotM(angle);
    mModel.setLocalMtx(&mMatrix);
    mModel.setScale(mScale);
    mModel.calc(false);
}
