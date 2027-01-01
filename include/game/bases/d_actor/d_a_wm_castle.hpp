#pragma once

#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/anm_chr.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/wm_support/d_cs_seq_mng.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>
#include <game/SMachine/m_adj_value.hpp>

class daWmCastleAdjMembers_c {
public:
    float mValue;
    float mValue2;
    mVec3_c mOffset;
    float mValue3;
    float mValue4;
};

/// @brief TBD
/// @ingroup
/// @paramtable
class daWmCastle_c : public dWmObjActor_c {
public:
    SET_GLOBAL_DATA(daWmCastleAdjMembers_c);

    /// @brief The available animations for this actor.
    enum Anim_e {
        cobCastleOpen,
        cobCastleClose,
        cobCastleOut,
        cobCastleShake,
        ANIM_COUNT
    };

    typedef void (daWmCastle_c::*ProcFunc)();

    daWmCastle_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmCastle_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    void createModel(); ///< Initializes the resources for the actor.
    void initState(); ///< Sets up the actor's initial state.

    void calcModel(); ///< Updates the model's transformation matrix.

    void init_exec(); ///< Process initialization function for the @ref dWmObjActor_c::PROC_TYPE_EXEC "exec" process type.
    void mode_exec(); ///< Process function for the @ref dWmObjActor_c::PROC_TYPE_EXEC "exec" process type.

    void FUN_808cd000();
    void FUN_808cd0c0(float rate, float frame);
    int FUN_808cd1b0(mVec3_c &nodePos);
    mVec3_c FUN_808cd210();
    static void FUN_808cd060(float rate, float frame);

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::smdl_c mModel; ///< The model.
    m3d::anmChr_c mChrAnim[ANIM_COUNT]; ///< The model animations.
    dCsSeqMng_c::CUTSCENE_e mCutsceneId;
    PROC_TYPE_e mCurrProc; ///< The current process type.

    bool mUnk2A0;
    mVec3_c mSurrenderPos;
    bool mHasSurrender;
    int mCutsceneTimer;
};
