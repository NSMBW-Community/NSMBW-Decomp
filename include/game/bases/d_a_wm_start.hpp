#pragma once
#include <game/bases/d_heap_allocator.hpp>
#include <game/mLib/m_3d/smdl.hpp>
#include <game/mLib/m_3d/anm_tex_pat.hpp>
#include <game/bases/d_wm_csvdata.hpp>
#include <game/bases/d_wm_obj_actor.hpp>

/// @brief The start node world map actor.
/// @ingroup bases
/// @paramtable
class daWmStart_c : public dWmObjActor_c {
public:
    struct GlobalData_t {
        float mUnk[4];
    };

    daWmStart_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmStart_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create();
    virtual int execute();
    virtual int draw();
    virtual int doDelete();

    virtual void processCutsceneCommand(int cutsceneCommandId, bool isFirstFrame);

    void createModel(); ///< Initializes the resources for the actor.
    void calcModel(); ///< Updates the model's transformation matrix.

    void FUN_808e7ed0();
    void FUN_808e7b30();

    void GetNodePos(const char* nodeName, mVec3_c &pos) {
        nw4r::g3d::ResMdl resMdl = mModel.getResMdl();
        u32 nodeId = m3d::getNodeID(resMdl, nodeName);
        mModel.getNodeWorldMtxMultVecZero(nodeId, pos);
    }

    u32 mUnk188; ///< @unused
    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::smdl_c mModel; ///< The model.
    m3d::anmTexPat_c mAnimTexPat; ///< The texture animation.

    dWmObjActor_c *mpKinokoHouseObj; ///< The Toad House map object attached to this node.
    dWmObjActor_c *mpCourseObj; ///< The course node object attached to this node.

    bool mUnk1EC;
    mVec3_c mUnk1F0;
    int mCutsceneTimer;
    bool mUnk200;

    ACTOR_PARAM_CONFIG(UnkParam, 8, 4);
    ACTOR_PARAM_CONFIG(VerticalArrow, 16, 4);
};
