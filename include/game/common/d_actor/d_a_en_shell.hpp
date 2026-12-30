#include <game/common/d_enemy/d_enemy.hpp>
#include <game/common/d_actor/d_a_en_carry.hpp>
#include <game/common/d_ef.hpp>
#include <game/common/d_enemy/d_en_fumi_check.hpp>
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_effect.hpp>
#include <game/SMachine/m_adj_value.hpp>

/// @brief The configuration for daEnShell_c.
/// @ingroup bases
class daEnShellAdjM_c {
public:
    s16 mSpinSpeed;
    s16 mUnkSpeed;
    float mSlideSpeedPowerup;
    float mSlideSpeedNoPowerup;
};

/// @brief The base class for shell-based enemies.
/// @ingroup bases
/// @statetable
/// @paramtable
class daEnShell_c : public daEnCarry_c {
public:
    SET_GLOBAL_DATA(daEnShellAdjM_c);

    /// Other actors can extend this enum to add new modes.
    /// @unofficial
    enum ShellMode_e {
        SHELL_MODE_BASE = 0,
        SHELL_MODE_NOKO_WALK = 1,
        SHELL_MODE_TOGEZO = 1,
        SHELL_MODE_PAIPO
    };

    daEnShell_c();
    virtual ~daEnShell_c();

    virtual void postExecute(fBase_c::MAIN_STATE_e status) override;
    virtual bool ActorDrawCullCheck() override;
    virtual void block_hit_init() override;
    virtual void boyonBegin() override {}
    virtual bool isSpinLiftUpEnable() override { return isState(StateID_Sleep) != 0; }
    virtual void setSpinLiftUpActor(dActor_c *carryingActor) override;
    virtual void setCarryFall(dActor_c *carryingActor, int collisionDelay) override;
    virtual void setEatTongue(dActor_c *actor) override;
    virtual bool setEatSpitOut(dActor_c *actor) override;
    virtual bool EtcDamageCheck(dCc_c *self, dCc_c *other) override;
    virtual void Normal_VsEnHitCheck(dCc_c *self, dCc_c *other) override;
    virtual void Normal_VsPlHitCheck(dCc_c *self, dCc_c *other) override;
    virtual void Normal_VsYoshiHitCheck(dCc_c *self, dCc_c *other) override;
    virtual bool hitCallback_Spin(dCc_c *self, dCc_c *other) override;
    virtual bool hitCallback_HipAttk(dCc_c *self, dCc_c *other) override;
    virtual bool hitCallback_YoshiHipAttk(dCc_c *self, dCc_c *other) override;
    virtual bool hitCallback_Shell(dCc_c *self, dCc_c *other) override;
    virtual bool hitCallback_Ice(dCc_c *self, dCc_c *other) override;
    virtual bool setDamage(dActor_c *actor) override;
    virtual void returnState_Ice() override;
    virtual bool checkComboClap(int max) override;
    virtual void FumiJumpSet(dActor_c *actor) override;
    virtual void FumiScoreSet(dActor_c *actor) override;
    virtual void YoshiFumiScoreSet(dActor_c *actor) override { daEnShell_c::FumiScoreSet(actor); }

    STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(daEnShell_c, DieFall);
    STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(daEnShell_c, Carry);
    STATE_VIRTUAL_FUNC_DECLARE(daEnShell_c, Sleep); ///< Remaining stationary after being jumped on.
    STATE_VIRTUAL_FUNC_DECLARE(daEnShell_c, Slide); ///< Sliding across the ground after being kicked.
    STATE_VIRTUAL_FUNC_DECLARE(daEnShell_c, Wakeup); ///< Waking up from the sleep state.
    STATE_VIRTUAL_FUNC_DECLARE(daEnShell_c, WakeupReverse); ///< Waking up after being flipped upside down.
    STATE_VIRTUAL_FUNC_DECLARE(daEnShell_c, WakeupTurn); ///< Turning around after waking up.

    virtual bool setPlayerDamage(dActor_c *actor) { return true; }
    virtual bool checkSleep();
    virtual void setEnemyTurn() {}
    virtual bool specialFumiProc(dActor_c *actor) { return false; }
    virtual bool specialFumiProc_Yoshi(dActor_c *actor) { return specialFumiProc(actor); }
    virtual bool isFumiInvalid() const { return false; }
    virtual void setAfterSleepState() {}
    virtual bool turnProc() { return false; }
    virtual void kickSE(int plrNo);
    virtual void kickEffect(mVec3_c pos) { dEf::createEffect_change("Wm_mr_kickhit", 0, &pos, nullptr, nullptr); }
    virtual bool isDieShell() { return true; }
    virtual void calcShellEffectPos() {}
    virtual void slideEffect() {}
    virtual bool isBlockHitDeath() const { return false; }

    /// @brief Loads the resources for the shell model and animation.
    /// @param arcName The name of the resource archive to load from.
    /// @param resPath The path within the archive to the model resource.
    /// @param modelName The name of the model resource.
    /// @param anmTexName The name of the texture animation resource (optional).
    /// @param animFrame The frame of the texture animation to start at.
    void createShell(const char *arcName, const char *resPath, const char *modelName, const char *anmTexName, float animFrame);
    void calcShellMdl();
    bool drawShell();
    void setKickSlide(dCc_c *self, dActor_c *other);
    bool nidogeriCheck(dActor_c *actor);
    bool checkMugenCombo(dActor_c *player); ///< Checks if the player is performing the staircase infinite jump trick.
    bool cullCheck();
    bool cullCheck_Shell();
    void setSlideThrowSpeed(dActor_c *actor);
    void setSlideKickSpeed(dActor_c *actor);
    void slideSpin();
    void setDeathInfo_CarryBgIn(dActor_c *);
    void adjustCarryCc();
    bool hasamiCheck();
    void setDeathInfo_Hasami();

    dHeapAllocator_c mAllocator;
    nw4r::g3d::ResFile mResFile;
    m3d::mdl_c mModel;
    m3d::anmChr_c mAnim;
    nw4r::g3d::ResAnmTexPat mResAnmTexPat;
    m3d::anmTexPat_c mAnimTex;
    sCcDatNewF mCcData;
    sBcOne mSensorHead;
    sBcMany mSensorFootNormal;
    sBcMany mSensorWall;
    sBcMany mSensorFootSlide;
    mEf::levelEffect_c mEffect;
    int mYoshiKickable; ///< Whether the shell can be kicked in any state by Yoshi.
    ShellMode_e mShellMode;
    mVec3_c mSlideEffectPos;
    mVec3_c mCarryPos;
    int mIsCarryFall;
    int mSlideAirAfterThrow;
    mVec2_c mCcOffset;
    mVec2_c mCcSize;

    /// @brief The actor which the player who jumped on the shell is currently carrying.
    /// @details This is used to prevent the carried actor from killing the shell.
    fBaseID_e mJumpPlayerCarryActorID;
    int mJumpPlayerNoCarryHitTimer; ///< For how long the shell will ignore collisions with @ref mJumpPlayerCarryActorID "the carried item".

    mAng mWakeupShakeAngle;
    mAng3_c mWakeupShakeAngle3D;
    u16 mSleepTimer; ///< How many frames longer the shell will remain asleep.
    u16 mCarryTimer; ///< How many more frames the sleep timer will remain paused while being carried.
    bool mIsFlipped; ///< Whether the shell is flipped upside down from a block hit.
    int mCarriedBy;
    int mIsMugenCombo;
    float mMugenComboSpeed;
    float mMugenComboPosX;

    ACTOR_PARAM_CONFIG(MugenComboAllowed, 20, 1);

    // [Unofficial constants]
    static const u16 smc_SLEEP_TIMER = 511;
    static const u16 smc_SLEEP_TIMER_SHAKE = 96;
};
