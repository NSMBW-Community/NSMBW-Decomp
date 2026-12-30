#pragma once

#include <game/common/d_base_actor.hpp>
#include <game/SMachine/m_sphere.hpp>

/// @brief The minimum required implementation for a cutscene actor.
/// @ingroup bases
class dMdActor_c : public dBaseActor_c {
    dMdActor_c(); ///< @copydoc dBaseActor_c::dBaseActor_c

    virtual int preCreate() override;
    virtual void postCreate(fBase_c::MAIN_STATE_e status) override;

    virtual int preDelete() override;
    virtual void postDelete(fBase_c::MAIN_STATE_e status) override;

    virtual int preExecute() override;
    virtual void postExecute(fBase_c::MAIN_STATE_e status) override;

    virtual int preDraw() override;
    virtual void postDraw(fBase_c::MAIN_STATE_e status) override;

    virtual ~dMdActor_c(); ///< @copydoc dBaseActor_c::~dBaseActor_c

    virtual int GetActorType() override;

    /// @brief Creates a child cutscene actor with the given parent. See
    /// @ref dBaseActor_c::construct(ProfileName, dBase_c*, u32, const mVec3_c*, const mAng3_c*)
    /// "dBaseActor_c::construct".
    static dMdActor_c *construct(ProfileName profName, dBase_c *base, u32 param, const mVec3_c *position, const mAng3_c *rotation);

private:
    mSphere_c mClipSphere; ///< A sphere representing the actor's visible area. @unused
};
