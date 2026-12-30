#pragma once
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>

/// @brief The unused sunken ship world map actor.
/// @ingroup bases
/// @paramtable
/// @unused
class daWmSinkShip_c : public dWmObjActor_c {
public:
    daWmSinkShip_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmSinkShip_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.

    dHeapAllocator_c mAllocator; ///< The allocator.
    m3d::smdl_c mModel; ///< The model.
};
