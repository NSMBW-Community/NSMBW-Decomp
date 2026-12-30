#pragma once
#include <game/common/d_heap_allocator.hpp>
#include <game/SMachine/m_3d/smdl.hpp>
#include <game/SMachine/m_3d/anm_tex_pat.hpp>
#include <game/common/d_wm/d_wm_obj_actor.hpp>
#include <game/bases/d_actor/d_a_wm_kinoko_base.hpp>
#include <game/SMachine/m_adj_value.hpp>

/// @brief The global configuration for daWmStart_c.
/// @ingroup bases
class daWmStartAdjMembers_c {
public:
    float mCameraParams[4]; ///< @todo Document this.
};

/// @brief The start node world map actor.
/// @ingroup bases
/// @paramtable
/// @paramtablenoinherit
class daWmStart_c : public dWmObjActor_c {
public:
    SET_GLOBAL_DATA(daWmStartAdjMembers_c);

    /// @brief The possible arrow directions.
    enum ARROW_DIR_e {
        RIGHT,
        UP
    };

    daWmStart_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmStart_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    virtual void demoExecute(dWmDemo::Cut_e cutsceneCommandId, bool isFirstFrame) override;

    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.

    /// @brief Assigns the start-node Toad House type if the last stage was cleared with matching timer digits (zorome).
    void setupKinokoHouseKind();
    void setupObjects(); ///< Spawns the attached Toad House and course node actors and sets their initial visibility.

    /// @brief Computes the world position of a model node.
    /// @param nodeName The node name to look up.
    /// @param pos The vector receiving the node position.
    void GetNodePos(const char *nodeName, mVec3_c &pos) const {
        nw4r::g3d::ResMdl resMdl = mModel.getResMdl();
        u32 nodeId = m3d::getNodeID(resMdl, nodeName);
        mModel.getNodeWorldMtxMultVecZero(nodeId, pos);
    }

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::smdl_c mModel; ///< The model.
    m3d::anmTexPat_c mAnimTexPat; ///< The texture animation.

    daWmKinokoBase_c *mpKinokoHouseObj; ///< The Toad House map object attached to this node.
    dWmObjActor_c *mpCourseObj; ///< The course node map object attached to this node.

    bool mNewKinokoHouse; ///< Whether a new Toad House was triggered and awaits a cutscene reveal.
    mVec3_c mCameraPos; ///< @todo Document this.
    int mCutsceneTimer; ///< The countdown timer for active cutscene commands.
    bool mIsKinokoKindSet; ///< Whether a start node Toad House type was assigned to the save data.

    ACTOR_PARAM_CONFIG(CreateStartNode, 8, 4); ///< Whether the start node must be created on the map.
    ACTOR_PARAM_CONFIG(ArrowDir, 16, 4); ///< The start node arrow orientation. Value is a ARROW_DIR_e.
};
