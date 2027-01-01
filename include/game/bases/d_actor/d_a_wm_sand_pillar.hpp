#pragma once
#include <game/common/d_effect.hpp>
#include <game/SStandard/state/s_State.hpp>
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/anm_chr.hpp>
#include <game/SMachine/m_3d/anm_tex_srt.hpp>
#include <game/SMachine/m_3d/mdl.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>
#include <game/SMachine/m_adj_value.hpp>

#define WM_SAND_PILLAR_NODE_COUNT 3

/// @brief The configuration for daWmSandPillar_c.
/// @ingroup bases
class daWmSandPillarAdjMembers_c {
public:
    float mStepInitialScale[WM_SAND_PILLAR_NODE_COUNT]; ///< The initial scale step when moving.
    float mStepAccel[WM_SAND_PILLAR_NODE_COUNT]; ///< The rate at which the scale step approaches mStepMaxScale.
    float mStepMaxScale[WM_SAND_PILLAR_NODE_COUNT]; ///< The maximum scale step.
    float mPosY[WM_SAND_PILLAR_NODE_COUNT]; ///< The base Y coordinate for the actor.
    float mBottomHeight[WM_SAND_PILLAR_NODE_COUNT]; ///< The height of the pillar when resting at the bottom.
    float mTopHeight[WM_SAND_PILLAR_NODE_COUNT]; ///< The height of the pillar when extended at the top.
    float mPulseBottomHeight[WM_SAND_PILLAR_NODE_COUNT]; ///< The height of the pillar when resting during a pulse.
    float mPulseTopHeight[WM_SAND_PILLAR_NODE_COUNT]; ///< The height of the pillar when extended during a pulse.
    int mPulseCount[WM_SAND_PILLAR_NODE_COUNT]; ///< The number of pulses before rising all the way to mTopScaleY.
    int mBottomWaitTime[WM_SAND_PILLAR_NODE_COUNT]; ///< The wait time at the bottom, in frames.
    int mTopWaitTime[WM_SAND_PILLAR_NODE_COUNT]; ///< The wait time at the top, in frames.
};

/// @brief The sand pillar world map actor.
/// @ingroup bases
/// @paramtable
/// @paramtablenoinherit
/// @statetable
class daWmSandPillar_c : public dWmObjActor_c {
public:
    SET_GLOBAL_DATA(daWmSandPillarAdjMembers_c);

    enum NodeType_e {
        NODE_0,
        NODE_1,
        NODE_2,
        NODE_COUNT
    };

    daWmSandPillar_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmSandPillar_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;

    virtual void finalUpdate() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    void createModel(); ///< Initializes the resources for the actor.
    void createEffect(); ///< Creates the sand effects.

    void calcModel(); ///< Updates the model's transformation matrix.
    void calcScaleStep(); ///< Updates the movement scale step.

    int getNodeIdx() { return ACTOR_PARAM(Node); }

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::mdl_c mModel; ///< The model.
    m3d::anmChr_c mChrAnim; ///< The model animation.
    nw4r::g3d::ResAnmTexSrt mResAnmTexSrt; ///< The texture animation resource.
    m3d::anmTexSrt_c mSrtAnim; ///< The texture animation.

    mVec3_c mInitialPos; ///< The actor's initial position.
    dEf::dLevelEffect_c mEffect1;
    dEf::dLevelEffect_c mEffect2;

    sFStateMgr_c<daWmSandPillar_c, sStateMethodUsr_FI_c> mStateMgr; ///< The state manager.

    BOOL mIsPulsing; ///< Whether the pillar is doing a regular pulse.
    int mWaitTimer; ///< The countdown timer for the Wait states.
    float mScaleStep; ///< The current scale step.
    float mTargetScaleStep; ///< The target scale step.
    int mRemainingPulses; ///< The remaining pulse cycles before the pillar moves all the way to the top.
    float mStepAccel; ///< The rate at which the scale step approaches mTargetScaleStep.
    BOOL mHasCourseCond; ///< Whether the actor is linked to a specific course.

    STATE_FUNC_DECLARE(daWmSandPillar_c, Ready); ///< Initial state.
    STATE_FUNC_DECLARE(daWmSandPillar_c, BottomWait); ///< Waiting at the bottom before pulsing.
    STATE_FUNC_DECLARE(daWmSandPillar_c, MoveReady); ///< Pulsing up and down before rising to full height.
    STATE_FUNC_DECLARE(daWmSandPillar_c, MoveUp); ///< Rising to the top scale.
    STATE_FUNC_DECLARE(daWmSandPillar_c, TopWait); ///< Waiting at the top before retracting.
    STATE_FUNC_DECLARE(daWmSandPillar_c, MoveDown); ///< Retracting back to the bottom scale.
    STATE_FUNC_DECLARE(daWmSandPillar_c, BottomWaitForever); ///< Waiting indefinitely at the bottom.
    STATE_FUNC_DECLARE(daWmSandPillar_c, TopWaitForever); ///< Waiting indefinitely at the top.
    STATE_FUNC_DECLARE(daWmSandPillar_c, TopWaitFromTheStart); ///< Initializing directly at the top before waiting indefinitely.

    ACTOR_PARAM_CONFIG(Node, 0, 8); ///< The index into the @ref daWmSandPillarAdjMembers_c "hardcoded node configuration".
};
