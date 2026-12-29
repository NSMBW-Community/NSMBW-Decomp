#pragma once
#include <game/bases/d_bg.hpp>
#include <game/bases/d_base.hpp>
#include <game/bases/d_eff_actor.hpp>
#include <game/bases/d_panel_obj_list.hpp>
#include <game/cLib/c_weak_ptr.hpp>

class dEffBlockFrag_c : public dEffActor_c {
public:
    struct HahenData_s {
        HahenData_s() {}
        ~HahenData_s() {}

        mVec3_c mPos;
        mVec3_c mSpeed;
        u8 m_18;
        u8 m_19;
    };

    ~dEffBlockFrag_c() override {}
    void create() override;
    void execute() override;
    void draw() override;
    void doDelete() override;

    dPanelObjList_c mPanelObjList[4];
    HahenData_s mHahenData[4];
    int mFragCount;
    int mSomeTimer;
    int mType;
    TWeakPtr_c<dBase_c> mBgRef[4];
};
