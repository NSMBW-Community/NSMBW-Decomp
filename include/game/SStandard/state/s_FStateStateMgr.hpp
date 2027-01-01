#pragma once
#include <game/SStandard/state/s_StateStateMgr.hpp>
#include <game/SStandard/state/s_FStateMgr.hpp>
#include <game/SStandard/state/s_StateMgr.hpp>
#include <game/SStandard/state/s_FState.hpp>
#include <game/SStandard/state/s_StateIDChk.hpp>
#include <game/SStandard/state/s_FStateFct.hpp>
#include <game/SStandard/state/s_FStateFct.hpp>

template <class T, class Method1, class Method2>
class sFStateStateMgr_c : public sStateStateMgr_c<T, sFStateMgr_c, Method1, Method2> {
public:
    sFStateStateMgr_c(T &owner, const sStateIDIf_c &initializeState) :
        sStateStateMgr_c<T, sFStateMgr_c, Method1, Method2>(owner, initializeState) {}
};
