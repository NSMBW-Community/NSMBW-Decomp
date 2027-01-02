#pragma once

#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/anm_chr.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/wm_support/d_cs_seq_mng.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>
#include <game/SMachine/m_adj_value.hpp>

/// @brief The configuration for daWmCastle_c.
/// @ingroup bases
class daWmCastleAdjMembers_c {
public:
    float mUnk00; ///< @unused
    float mUnk04; ///< @unused
    mVec3_c mOffset; ///< @todo Figure out what this offset is used for.
    float mUnk14; ///< @unused
    float mUnk18; ///< @unused
};

/// @brief The world map castle actor.
/// @ingroup bases
/// @paramtable
class daWmCastle_c : public dWmObjActor_c {
public:
    SET_GLOBAL_DATA(daWmCastleAdjMembers_c);

    /// @brief The available animations for this actor.
    enum Anim_e {
        cobCastleOpen, ///< The door open animation.
        cobCastleClose, ///< The door close animation.
        cobCastleOut, ///< The shake animation for when the player is kicked out of the castle.
        cobCastleShake, ///< The shake animation for when the world map boss jumps into the castle.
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

    /// @brief Gets the position the WM_SURRENDER actor should be created at.
    /// @param surrenderPos The vector where the position the WM_SURRENDER actor will be written to.
    /// @return Always returns <tt>1</tt>.
    int getSurrenderPos(mVec3_c &surrenderPos);
    void createSurrender(); ///< Creates the WM_SURRENDER actor, unless already created.

    mVec3_c getUnkPos(); ///< @todo Figure out what this position is used for.

    /// @brief Plays the castle shake animation and related effects, unless already playing.
    /// @param rate The animation speed.
    /// @param frame The animation's starting frame.
    void _startShake(float rate, float frame);
    static void startShake(float rate, float frame); ///< @copydoc _startShake

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::smdl_c mModel; ///< The model.
    m3d::anmChr_c mChrAnim[ANIM_COUNT]; ///< The model animations.
    dCsSeqMng_c::CUTSCENE_e mCutsceneId; ///< The cutscene to play.
    PROC_TYPE_e mCurrProc; ///< The current process type.

    bool mIsOpen; ///< Whether the castle doors are open.
    mVec3_c mSurrenderPos; ///< The position of the WM_SURRENDER actor.
    bool mHasSurrender; ///< Whether the WM_SURRENDER actor has been created.
    int mCutsceneTimer; ///< The countdown timer for active cutscene commands.
};
