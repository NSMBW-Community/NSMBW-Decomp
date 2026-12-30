#pragma once

#include <game/common/d_base_actor.hpp>
#include <game/SMachine/m_3d.hpp>
#include <game/SMachine/m_sphere.hpp>

/// @brief The minimum required implementation for a world map actor.
/// @ingroup bases
class dWmActor_c : public dBaseActor_c {
public:
    dWmActor_c(); ///< @copydoc dBaseActor_c::dBaseActor_c

protected:
    virtual int preCreate() override;
    virtual void postCreate(fBase_c::MAIN_STATE_e status) override;

    virtual int preDelete() override;
    virtual void postDelete(fBase_c::MAIN_STATE_e status) override;

    virtual int preExecute() override;
    virtual void postExecute(fBase_c::MAIN_STATE_e status) override;

    virtual int preDraw() override;
    virtual void postDraw(fBase_c::MAIN_STATE_e status) override;

    virtual ~dWmActor_c(); ///< @copydoc dBaseActor_c::~dBaseActor_c

    virtual int GetActorType() override;

    /// @brief Creates a world map actor without a parent. See dBaseActor_c::construct.
    static dWmActor_c *construct(ProfileName profName, u32 param, const mVec3_c *position, const mAng3_c *rotation);

    /// @brief Creates a child world map actor with the given parent. See
    /// @ref dBaseActor_c::construct(ProfileName, dBase_c*, u32, const mVec3_c*, const mAng3_c*)
    /// "dBaseActor_c::construct".
    static dWmActor_c *construct(ProfileName profName, dBase_c *base, u32 param, const mVec3_c *position, const mAng3_c *rotation);

    static void setSoftLight_Map(m3d::bmdl_c &mdl); ///< @copydoc dGameCom::SetSoftLight_Map
    static void setSoftLight_MapObj(m3d::bmdl_c &mdl); ///< @copydoc dGameCom::SetSoftLight_MapObj
    static void setSoftLight_Enemy(m3d::bmdl_c &mdl); ///< @copydoc dGameCom::SetSoftLight_Enemy
    static void setSoftLight_Boss(m3d::bmdl_c &mdl); ///< @copydoc dGameCom::SetSoftLight_Boss

protected:
    mSphere_c mClipSphere; ///< A sphere representing the actor's visible area.
};
