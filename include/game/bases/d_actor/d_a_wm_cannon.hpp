#pragma once
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>

/// @brief The actor for the Warp Cannons found on the World Map.
/// @ingroup bases
/// @paramtable
class daWmCannon_c : public dWmObjActor_c {
public:
    daWmCannon_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmCannon_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    void setClipSphere(); ///< Sets the @ref mClipSphere "clip sphere" for the actor.
    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.

    dHeapAllocator_c mAllocator; ///< The allocator.
    m3d::smdl_c mModel; ///< The model.
    u32 mUnk200; ///< @unused
};
