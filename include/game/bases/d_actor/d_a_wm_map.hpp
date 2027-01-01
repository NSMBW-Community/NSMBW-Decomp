#pragma once

#include <game/common/d_wm/d_wm_connect.hpp>
#include <game/common/d_wm/d_wm_csvdata.hpp>
#include <game/common/d_wm/d_wm_demo_actor.hpp>
#include <game/common/d_heap_allocator.hpp>
#include <game/common/d_wm/d_wm_map_model.hpp>

class daWmMap_c : public dWmDemoActor_c {
public:
    int GetNodeCount(int); ///< @unofficial
    void GetNodePos(s32 nodeIdx, mVec3_c &pos);
    void GetNodePos(const char *nodeName, mVec3_c &pos);
    static u8 GetCurrentWorld(); ///< @unofficial

    dHeapAllocator_c mAllocator;
    dWmMapModel_c mModels[4];
    u8 mPad1[0x20c];
    int currIdx;
    u8 mPad2[0x4];
    dCsvData_c mCsvData[4];
    dWmConnect_c mWmConnect[4];

    static daWmMap_c *m_instance;
};
