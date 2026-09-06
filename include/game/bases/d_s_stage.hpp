#pragma once
#include <game/common/d_scene.hpp>
#include <game/common/d_course_data.hpp>
#include <game/bases/d_gamedisplay.hpp>
#include <game/common/d_info.hpp>
#include <game/common/d_fader.hpp>
#include <game/common/d_otehon_clear.hpp>
#include <game/SMachine/m_vec.hpp>
#include <constants/game_constants.h>
#include <lib/egg/gfxe/eggScreen.h>
#include <lib/egg/gfxe/eggLookAtCamera.h>
#include <lib/egg/gfxe/eggScreen.h>

class dCamera_c : public dBase_c {
public:
    EGG::Screen mScreen;
    EGG::LookAtCamera mCamera0;
    EGG::OrthoData mProject1;
    EGG::LookAtCamera mCamera1;
    EGG::OrthoData mProject2;
    EGG::LookAtCamera mCamera2;
    u32 mCameraID;
    mVec3_c mCameraPos;
    mVec3_c mTargetPos;
    mVec3_c mCamUp;
    mVec3_c mCenterPos;
};

class dScStage_c : public dScene_c {
public:
    enum Exit_e {
        EXIT_0,
        EXIT_1,
        EXIT_2,
        EXIT_3
    };

    /// @brief The possible stage loop types.
    enum LOOP_TYPE_e {
        LOOP_NONE, ///< No stage looping occurs.
        LOOP_EDGES, ///< The stage loops around on the zone edges. Only works for specific zone sizes.
        LOOP_SECTION, ///< The stage loops in specific sections.
        LOOP_COUNT,
    };

    static void play();

    typedef void (*changePosFunc)(mVec3_c *);
    static void setChangePosFunc(int);

    static void setTitleReplayRandomTable();

    static void setNextScene(ProfileName, int, Exit_e, dFader_c::fader_type_e);

    static void createReplayDataHeap(EGG::Heap *heap, u32 size, int options);

    static dGameDisplay_c *getGameDisplay();

    static bool getCourseIn() { return m_isCourseIn; }

    char pad[0x1198];
    u8 mCurrWorld;
    u8 mCurrCourse;
    u8 mCurrFile;
    u8 mCurrAreaNo;
    u8 mCurrLayer;
    u8 mCurrGotoNo;

    u8 getCurrWorld() const { return mCurrWorld; }
    u8 getCurrArea() const { return mCurrAreaNo; }

    static dScStage_c *getInstance() { return m_instance; }
    static Exit_e getExitMode() { return m_exitMode; }
    static dCamera_c *getCamera(int);

    static float getLoopPosX(float x);
    static u32 m_exeFrame;
    static int m_loopType;
    static daPyLabel::Type_e mCollectionCoin[STAR_COIN_COUNT];
    static int m_titleCount;
    static u8 m_titleRandomTable[];

    static const char mCdArcName[];

    static bool m_isCourseIn; ///< Whether the game is transitioning from a non-stage scene to a stage scene.
    static bool m_isCourseOut; ///< Whether the game is transitioning from a stage scene to a non-stage scene.
    static dOtehonClear_c *m_OtehonClear_p;
    static bool m_KoopaJrEscape;
    static dInfo_c::GameMode_e m_gameMode;
    static Exit_e m_exitMode;

    static int m_miniGame;
    static bool m_isStaffCredit;
    static changePosFunc changePos;
    static dScStage_c *m_instance;

    ACTOR_PARAM_CONFIG(File, 8, 4);
    ACTOR_PARAM_CONFIG(NextGotoID, 0, 8);
};
