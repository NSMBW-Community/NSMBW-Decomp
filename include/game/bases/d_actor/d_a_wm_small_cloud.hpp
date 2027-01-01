#pragma once
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>
#include <game/wm_support/d_wm_bgm_sync.hpp>
#include <game/SMachine/m_adj_value.hpp>

/// @brief The configuration for daWmSmallCloud_c.
/// @ingroup bases
class daWmSmallCloudAdjMembers_c {
public:
    dWmBgmSync_c::SyncParam_s mBgmParamW6; ///< The BGM sync parameters for World 6.
    dWmBgmSync_c::SyncParam_s mBgmParam; ///< The BGM sync parameters for all other worlds.
};

/**
* @brief The actor for small moving clouds on the World 6 and World 7 maps.
* @details Loads a cloud model and animation based on the chosen cloud variant.
* For the World 6 cloud, visibility depends on whether World 6-Castle has been cleared.
* Animation playback is synchronized with background music using #mpBgmSync, which adjusts animation rate dynamically.
* @ingroup bases
* @paramtable
* @paramtablenoinherit
*/
class daWmSmallCloud_c : public dWmObjActor_c {
public:
    SET_GLOBAL_DATA(daWmSmallCloudAdjMembers_c);

    /// @brief The possible cloud models.
    enum MODEL_TYPE_e {
        W7_MoveCloud01,
        W7_MoveCloud02,
        W7_MoveCloud03,
        W6_Cloud,
        MODEL_TYPE_COUNT
    };

    /// @brief The available animations for this actor.
    enum ANIM_e {
        MOVE, ///< Movement animation, the actual animation is based on the @ref MODEL_TYPE_e "Type parameter".
        ANIM_COUNT
    };

    typedef void (daWmSmallCloud_c::*ProcFunc)();

    daWmSmallCloud_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmSmallCloud_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    void createModel(); ///< Initializes the resources for the actor.
    void initState(); ///< Sets up the actor's initial state.

    void calcModel(); ///< Updates the model's transformation matrix.
    void calcNodePos(); ///< Updates the actor's position based on the model node's position.

    void init_exec(); ///< Process initialization function for the @ref dWmObjActor_c::PROC_TYPE_EXEC "exec" process type.
    void mode_exec(); ///< Process function for the @ref dWmObjActor_c::PROC_TYPE_EXEC "exec" process type.

    int GetCloudType() { return ACTOR_PARAM(Type); }

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::smdl_c mModel; ///< The model.
    m3d::anmChr_c mChrAnim[ANIM_COUNT]; ///< The model animations.

    u32 mUnk1F0; ///< @unused
    PROC_TYPE_e mCurrProc; ///< The current process type.
    dWmBgmSync_c *mpBgmSync; ///< The background music synchronization helper.

    ACTOR_PARAM_CONFIG(Type, 0, 8); ///< The cloud model type. Value is a MODEL_TYPE_e.
};
