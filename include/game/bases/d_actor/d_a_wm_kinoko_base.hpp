#pragma once
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/mdl.hpp>
#include <game/SMachine/m_3d/anm_chr.hpp>
#include <game/SMachine/m_3d/anm_chr_blend.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>

/**
 * @brief The base class for Toad House world map objects.
 * @details Derived classes must implement #setResNames to configure #mpResFileName and #mpResAnimNames,
 * and #getNodeName to supply the target node name for cutscene effects.
 * @decompnote{Although this class registers an actor profile, it should not be instantiated directly because
 * #mpResFileName and #mpResAnimNames are not initialized in the base class, which will crash the game.}
 * @ingroup bases
 * @paramtable
 */
class daWmKinokoBase_c : public dWmObjActor_c {
public:

    /// @brief The available animations for this actor.
    enum ANIM_e {
        KINOKO_APPEAR, ///< The appear animation for the house.
        KINOKO_TRUNK_APPEAR, ///< The appear animation for the trunk beneath the house.
        ANIM_COUNT
    };

    daWmKinokoBase_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmKinokoBase_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    virtual void vf_78() {} ///< Does nothing. @unused

    /// @brief Optional per-frame hook called by execute().
    /// @decompnote{No functionality in the base game; available for derived classes to override.}
    virtual void vf_7c() {}

    /// @brief Sets the @ref mpResFileName "resource file" and @ref mpResAnimNames "model animations" to be used for the actor.
    virtual void setResNames() {}
    virtual const char *getNodeName() { return ""; } ///< Gets the node name.

    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.
    void initState(); ///< Sets up the actor's initial state.

    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::mdl_c mModel; ///< The model.
    m3d::anmChr_c mAnimChr[ANIM_COUNT]; ///< The model animations.
    m3d::anmChrBlend_c mAnimChrBlend; ///< The model animation manager.
    nw4r::g3d::ResFile mAnimResFile; ///< The resource file providing the model animations.

    int mCutsceneTimer; ///< The countdown timer for active cutscene commands.
    const char **mpResAnimNames; ///< The model animation names.
    const char *mpResFileName; ///< The name of the resource file to load assets from.

    static const char *scResAnimNames[ANIM_COUNT]; ///< The model animation names for the base class. @hideinitializer @unused

    ACTOR_PARAM_CONFIG(CreateStartKinokoHouse, 0x10, 0x10); ///< Whether the start node Toad House can be created on the map.
};
