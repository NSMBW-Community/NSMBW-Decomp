#pragma once
#include <game/bases/d_heap_allocator.hpp>
#include <game/mLib/m_3d/mdl.hpp>
#include <game/bases/d_wm_obj_actor.hpp>

/// @brief The unused sunken ship world map actor.
/// @ingroup bases
/// @paramtable
/// @unused
class daWmSinkShip_c : public dWmObjActor_c {
public:
    daWmSinkShip_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmSinkShip_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create();
    virtual int execute();
    virtual int draw();
    virtual int doDelete();

    virtual void processCutsceneCommand(int cutsceneCommandId, bool isFirstFrame);

    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.

    dHeapAllocator_c mAllocator; ///< The allocator.
    m3d::smdl_c mModel; ///< The model.
};
