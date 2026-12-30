#include <game/common/d_actor/d_a_en_shell.hpp>
#include <game/common/d_effect.hpp>

/// @brief The base class for Spinys.
/// @ingroup bases
/// @statetable
/// @paramtable
class daEnTogezoBase_c : public daEnShell_c {
public:
    daEnTogezoBase_c() {}
    virtual ~daEnTogezoBase_c() {}

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;
    virtual void deleteReady() override;
    virtual void block_hit_init() override;
    virtual bool setEatSpitOut(dActor_c *eatingActor) override;
    virtual bool hitCallback_Slip(dCc_c *self, dCc_c *other) override { return false; }
    virtual bool createIceActor() override;

    virtual void finalUpdate() override { calcMdl(); }

    STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(daEnTogezoBase_c, DieFall);
    STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(daEnTogezoBase_c, Wakeup);
    STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(daEnTogezoBase_c, WakeupReverse);
    STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(daEnTogezoBase_c, WakeupTurn);
    STATE_FUNC_DECLARE(daEnTogezoBase_c, Walk); ///< Walking on the ground.
    STATE_FUNC_DECLARE(daEnTogezoBase_c, Pipo); ///< Rolled up in a ball.
    STATE_FUNC_DECLARE(daEnTogezoBase_c, Change_Pipo); ///< Transforming into a ball.
    STATE_FUNC_DECLARE(daEnTogezoBase_c, Change_Togezo); ///< Transforming into a regular spiny.
    STATE_FUNC_DECLARE(daEnTogezoBase_c, Turn); ///< Turning around while walking.

    virtual bool setPlayerDamage(dActor_c *actor) override;
    virtual bool specialFumiProc(dActor_c *actor) override;
    virtual bool specialFumiProc_Yoshi(dActor_c *actor) override;
    virtual bool isFumiInvalid() const override { return !mIsFlipped; }
    virtual void setAfterSleepState() override;
    virtual bool turnProc() override;
    virtual bool isDieShell() override;
    virtual bool isBlockHitDeath() const override;

    virtual void setEnemyTurn() override {
        if (isState(StateID_Walk)) {
            changeState(StateID_Turn);
        }
    }

    virtual void initialize() {}
    virtual bool isCullCheckOk() { return true; }
    virtual void calcCatchPos() {}

    void createModel();
    void calcMdl();
    void calcPaipoMdl();
    void calcTogezoMdl();
    void drawTogezo();
    void drawPaipo();
    bool checkRyusa();
    void ryusaEffect();
    void pipoRolling();
    void pipoWallBound();
    void landonEffect(float height);

    u8 mPad1[0x4];
    dHeapAllocator_c mAllocator; ///< The allocator used for the resources of this actor.
    nw4r::g3d::ResFile mTogezoResFile; ///< The resource file for the spiny.
    m3d::mdl_c mTogezoModel; ///< The spiny model.
    m3d::anmChr_c mTogezoAnim; ///< The spiny's animation.
    nw4r::g3d::ResFile mPaipoResFile; ///< The resource file for the rolled up spiny.
    m3d::smdl_c mPaipoMdl; ///< The model for the rolled up spiny.
    u32 mChangeTimer; ///< Timer used for transforming between spiny and rolled up spiny.
    u8 mPad2[0x2];
    u8 mPipoDir; ///< The direction the rolled up spiny is moving. Used to determine if the spiny should turn around when it unrolls.
    s16 mPipoRollSpeed; ///< The speed at which the spiny unrolls.
    u8 mPad3[0x6];
    s16 m_894;
    u32 mPipoTouchedGround; ///< Whether the rolled up spiny has touched the ground since rolling up.
    dEf::dLevelEffect_c mLevelEffect;

    ACTOR_PARAM_CONFIG(DieOnBlockHit, 4, 1);

    static const sBcOne smc_toge_head;
    static const sBcMany smc_toge_foot;
    static const sBcMany smc_toge_wall;
    static const sBcMany smc_sakasa_toge_foot;
    static const sBcOne smc_pipo_head;
    static const sBcMany smc_pipo_foot;
    static const sBcMany smc_pipo_wall;
    static const sCcDatNewF smc_toge_cc;
    static const float smc_WALK_SPEED_DAT[2];
    static const s16 smc_ROTATE_SPEED_DAT[2];
    static const s16 smc_ANGLE_Y[2];
};
