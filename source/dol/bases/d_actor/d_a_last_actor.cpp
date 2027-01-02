#include <game/bases/d_actor/d_a_last_actor.hpp>
#include <game/common/d_game_common.hpp>
#include <game/common/d_actor/d_actor.hpp>
#include <game/common/d_scene.hpp>
#include <game/common/d_movie.hpp>
#include <game/common/d_effectmanager.hpp>
#include <game/SFramework/f_profile.hpp>
#include <lib/egg/util/eggEffectManager.hpp>

BASE_PROFILE(LASTACTOR, dLastActor_c);

int dLastActor_c::create() {
    return SUCCEEDED;
}

int dLastActor_c::doDelete() {
    return SUCCEEDED;
}

int dLastActor_c::execute() {
    if (EGG::EffectManager::sEffectManager != nullptr) {
        if (dScene_c::m_nowScene == fProf::WORLD_MAP) {
            EffectManager_c::calcGroupForWm();
        } else if (dScene_c::m_nowScene == fProf::MOVIE) {
            if (!dScMovie_c::m_instance->mMovieEnded || dScMovie_c::m_instance->mEffectCreated) {
                EffectManager_c::calcGroup();
            }
        } else {
            EffectManager_c::calcGroup();
        }
    }

    dGameCom::setGameStop();
    dActor_c::mExecStop = dActor_c::mExecStopReq;
    dActor_c::mDrawStop = dActor_c::mDrawStopReq;

    return SUCCEEDED;
}

int dLastActor_c::draw() {
    return SUCCEEDED;
}

dLastActor_c::~dLastActor_c() {}
