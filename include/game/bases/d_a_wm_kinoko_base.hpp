#pragma once
#include <game/bases/d_heap_allocator.hpp>
#include <game/mLib/m_3d/mdl.hpp>
#include <game/mLib/m_3d/anm_chr.hpp>
#include <game/mLib/m_3d/anm_chr_blend.hpp>
#include <game/bases/d_wm_obj_actor.hpp>

/// @brief TBD
/// @ingroup bases
/// @paramtable
class daWmKinokoBase_c : public dWmObjActor_c {
public:
    enum ANIM_e {
        ANIM_0,
        ANIM_1,
        ANIM_COUNT
    };

    daWmKinokoBase_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
    ~daWmKinokoBase_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

    virtual int create();
    virtual int execute();
    virtual int draw();
    virtual int doDelete();

    virtual void processCutsceneCommand(int cutsceneCommandId, bool isFirstFrame);

    virtual void vf_78() {} ///< @unused
    virtual void vf_7c() {} ///< @unused
    virtual void setResNames() {}
    virtual const char *getNodeName() { return ""; }

    void createModel(); ///< Initializes the resources for the actor.
    void initState(); ///< Does nothing.

    void calcModel(); ///< Updates the model's transformation matrix.

    dHeapAllocator_c mAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::mdl_c mModel; ///< The model.
    m3d::anmChr_c mAnimChr[ANIM_COUNT];
    m3d::anmChrBlend_c mAnimChrBlend;
    nw4r::g3d::ResFile mFallbackResFile; ///< The fallback resource file.

    int mCutsceneTimer; ///< The countdown timer for active cutscene commands.
    const char **mpResAnimNames;
    const char *mpResFileName;

    static const char *scResAnimNames[ANIM_COUNT]; ///< @unused

    ACTOR_PARAM_CONFIG(UnkParam, 0x10, 0x10);
};
