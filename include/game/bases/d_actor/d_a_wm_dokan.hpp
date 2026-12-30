#pragma once
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>

/// @brief The actor for non-moving pipes found on the World Map.
/// @details This actor's internal model is unused. The pipe model must be added to the World Map itself.
/// @ingroup bases
/// @paramtable
class daWmDokan_c : public dWmObjActor_c {
public:
    daWmDokan_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmDokan_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    dHeapAllocator_c mAllocator; ///< The allocator. @unused
    m3d::smdl_c mModel; ///< The model. @unused
};
