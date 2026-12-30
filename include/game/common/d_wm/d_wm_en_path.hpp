#pragma once
#include <game/common/d_wm/d_wm_connect.hpp>
#include <game/SMachine/m_vec.hpp>
#include <constants/game_constants.h>

/// @unofficial
struct dWmPathPoint_s {
    const char *mpName;
    int mIndex;
    int mPointIndex;
    dWmPathPoint_s *mpNext;
    dWmPathPoint_s *mpPrev;
};

class dWmEnPath_c {
public:
    enum PathDir_e {
        PATH_DIR_NORMAL,
        PATH_DIR_REVERSE,
        PATH_DIR_INITIAL
    };

    dWmEnPath_c();
    virtual ~dWmEnPath_c();

    bool initialize(const char **names, int count, dWmConnect_c &connect, bool cyclic, PathDir_e dir);

    void SetStartPoint(int index);
    int GetNextPointIdx();
    int GetPathPointNo(const char *name);
    dWmPathPoint_s *GetNextPointInfo(bool updateDirection);
    void UpdatePoint();
    bool isPointIn(int pointIndex);

    dWmPathPoint_s mPoints[WM_ENEMY_PATH_MAX_POINT_COUNT];
    dWmPathPoint_s *mpCurrentPoint;
    PathDir_e mDir1;
    PathDir_e mDir2;
    bool mAdvancePoint;
};
