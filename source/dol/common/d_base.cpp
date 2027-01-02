#include <game/common/d_base.hpp>
#include <game/common/d_game_common.hpp>
#include <game/SFramework/f_profile.hpp>
#include <constants/sjis_constants.h>
/// @file

/// @brief Random seed written to after dBase_c::preDraw.
/// @decompnote{Not part of the dBase_c class as its mangled hash is the same as the demangled hash.}
/// @anchor g_basesRandomSeed
/// @unofficial
/// @unused
static u32 g_basesRandomSeed;

dBase_c::dBase_c() :
    mpKindString(getKindString()),
    mpNameString(dProf_getName(mProfName)) {}

dBase_c::~dBase_c() {}

dBase_c *dBase_c::searchBaseByProfName(ProfileName profile, const dBase_c *parent) {

    // [Possibly a stripped assert? No way someone is this dumb]
    const dBase_c *searchParent;
    if (parent != nullptr) {
        searchParent = parent;
    } else {
        searchParent = nullptr;
    }

    dBase_c *foundBase = (dBase_c *) fManager_c::searchBaseByProfName(profile, searchParent);

    // [Same here]
    if (foundBase != nullptr) {
        return foundBase;
    }
    return nullptr;
}

int dBase_c::preCreate() {
    return (fBase_c::preCreate() != NOT_READY);
}

void dBase_c::postCreate(fBase_c::MAIN_STATE_e status) {
    fBase_c::postCreate(status);
}

int dBase_c::preDelete() {
    return (fBase_c::preDelete() != NOT_READY);
}

void dBase_c::postDelete(fBase_c::MAIN_STATE_e status) {
    fBase_c::postDelete(status);
}

int dBase_c::preExecute() {
    getKindString();
    return fBase_c::preExecute();
}

void dBase_c::postExecute(fBase_c::MAIN_STATE_e status) {
    fBase_c::postExecute(status);
}

int dBase_c::preDraw() {
    g_basesRandomSeed = dGameCom::getRandomSeed();
    return fBase_c::preDraw();
}

void dBase_c::postDraw(fBase_c::MAIN_STATE_e status) {
    fBase_c::postDraw(status);
}

const char *dBase_c::getKindString() const {
    return D_BASE_KIND_STRING;
}

namespace {

/// @brief Module loading callback for the scrapped relocatable profile system.
/// @unused
/// @return Always returns @ref fBase_c::PACK_RESULT_e::FAILED "FAILED".
int loadAsyncCb(fBase_c *) {
    return fBase_c::FAILED;
}

/// @brief Module unloading callback for the scrapped relocatable profile system.
/// @unused
void unloadCb(fBase_c *) {}

} // namespace

void dBase_c::initLoader() {
    fBase_c::sLoadAsyncCallback = &loadAsyncCb;
    fBase_c::sUnloadCallback = &unloadCb;
}

dBase_c *dBase_c::createBase(ProfileName profName, dBase_c *parent, u32 param, u8 groupType) {
    return (dBase_c *) fBase_c::createChild(profName, parent, param, groupType);
}

dBase_c *dBase_c::createRoot(ProfileName profName, u32 param, u8 groupType) {
    return (dBase_c *) fBase_c::createRoot(profName, param, groupType);
}
