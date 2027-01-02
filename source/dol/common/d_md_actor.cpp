#include <game/common/d_md_actor.hpp>
#include <game/common/d_game_common.hpp>
#include <game/wm_support/d_world_camera.hpp>
#include <game/common/d_info.hpp>

dMdActor_c::dMdActor_c() : mClipSphere(mVec3_c::Zero, 0.0f) {}

dMdActor_c::~dMdActor_c() {}

int dMdActor_c::preCreate() {
    return dBaseActor_c::preCreate() != NOT_READY;
}

void dMdActor_c::postCreate(fBase_c::MAIN_STATE_e status) {
    dBaseActor_c::postCreate(status);
}

int dMdActor_c::preDelete() {
    if (dBaseActor_c::preDelete() == NOT_READY) {
        return NOT_READY;
    }
    return SUCCEEDED;
}

void dMdActor_c::postDelete(fBase_c::MAIN_STATE_e status) {
    dBaseActor_c::postDelete(status);
}

int dMdActor_c::preExecute() {
    if (dBaseActor_c::preExecute() == NOT_READY) {
        return NOT_READY;
    }

    if (dGameCom::isGameStop(dGameCom::GAME_STOP_ANY)) {
        return NOT_READY;
    }

    if (dInfo_c::m_instance->mIsWorldSelect) {
        return NOT_READY;
    }

    mClipSphere.mCenter = mPos;

    return SUCCEEDED;
}

void dMdActor_c::postExecute(fBase_c::MAIN_STATE_e status) {
    dBaseActor_c::postExecute(status);
}

int dMdActor_c::preDraw() {
    if (dBaseActor_c::preDraw() == NOT_READY) {
        return NOT_READY;
    }

    mClipSphere.mCenter = mPos;

    if (!mClipSphere.isZero() && !dWCamera_c::m_instance->mViewClip.CheckClipSphere(&mClipSphere)) {
        return NOT_READY;
    }

    if (dInfo_c::m_instance->mIsWorldSelect) {
        return NOT_READY;
    }

    return SUCCEEDED;
}

void dMdActor_c::postDraw(fBase_c::MAIN_STATE_e status) {
    dBaseActor_c::postDraw(status);
}

dMdActor_c *dMdActor_c::construct(ProfileName profName, dBase_c *base, u32 param, const mVec3_c *position, const mAng3_c *rotation) {
    return (dMdActor_c *) dBaseActor_c::construct(profName, base, param, position, rotation);
}

int dMdActor_c::GetActorType() {
    return ACTOR_MAP_GENERIC;
}
