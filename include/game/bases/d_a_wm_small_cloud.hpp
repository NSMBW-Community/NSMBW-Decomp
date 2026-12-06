#pragma once
#include <game/bases/d_heap_allocator.hpp>
#include <game/mLib/m_3d/smdl.hpp>
#include <game/bases/d_wm_obj_actor.hpp>
#include <game/bases/d_wm_bgm_sync.hpp>

/// @brief TBD
/// @ingroup bases
/// @paramtable
class daWmSmallCloud_c : public dWmObjActor_c {
public:
    /// @brief The global configuration for the actor.
    struct GlobalData_t {
        s16 mBgmValueW6_0; ///< @todo Document this.
        s16 mBgmValueW6_1; ///< @todo Document this.
        s16 mBgmValue_0; ///< @todo Document this.
        s16 mBgmValue_1; ///< @todo Document this.
    };

    enum NODE_e {
        W7_MoveCloud01,
        W7_MoveCloud02,
        W7_MoveCloud03,
        W6_Cloud,
        NODE_COUNT
    };

    /// @brief The available animations for this actor.
    enum ANIM_e {
        MOVE, ///< Movement animation, actual animation is based on the Node parameter.
        ANIM_COUNT
    };

    typedef void (daWmSmallCloud_c::*ProcFunc)();

    daWmSmallCloud_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmSmallCloud_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create();
    virtual int execute();
    virtual int draw();
    virtual int doDelete();

    virtual void processCutsceneCommand(int cutsceneCommandId, bool isFirstFrame);

    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.
    void FUN_808e7570();
    void getNodePos();

    void init_exec(); ///< Process initialization function for the @ref dWmObjActor_c::PROC_TYPE_EXEC "exec" process type.
    void mode_exec(); ///< Process function for the @ref dWmObjActor_c::PROC_TYPE_EXEC "exec" process type.

    int GetNodeIdx() { return ACTOR_PARAM(Node); }

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::smdl_c mModel; ///< The model.
    m3d::anmChr_c mChrAnim[ANIM_COUNT]; ///< The model animations.

    u32 mUnk1F0; ///< @unused
    PROC_TYPE_e mCurrProc; ///< The current process type. See dWmObjActor_c::PROC_TYPE_e.
    dWmBgmSync_c *mpBgmSync; ///< The background music synchronization helper.

    ACTOR_PARAM_CONFIG(Node, 0, 8); ///< The index into the hardcoded animation table.
};
