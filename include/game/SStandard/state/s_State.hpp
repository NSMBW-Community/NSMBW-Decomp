#pragma once
#include <game/SStandard/state/s_FStateStateMgr.hpp>
#include <game/SStandard/state/s_FStateMgr.hpp>
#include <game/SStandard/state/s_StateMethodUsr_FI.hpp>
#include <game/SStandard/state/s_FStateVirtualID.hpp>
/// @file

/// @addtogroup state
/// @{

/// @brief Declares a state.
/// @param class The class name.
/// @param name The state name.
/// @hideinitializer
#define STATE_FUNC_DECLARE(class, name) \
    void initializeState_##name(); \
    void executeState_##name(); \
    void finalizeState_##name(); \
    static sFStateID_c<class> StateID_##name

/// @brief Declares a virtual state.
/// @param class The class name.
/// @param name The state name.
/// @hideinitializer
#define STATE_VIRTUAL_FUNC_DECLARE(class, name) \
    virtual void initializeState_##name(); \
    virtual void executeState_##name(); \
    virtual void finalizeState_##name(); \
    static sFStateVirtualID_c<class> StateID_##name; \
    template <typename T> static typename T::StateIDSelf_##name StateBaseGetter##name(int) {} \
    template <typename T> static sStateID_c StateBaseGetter##name(...) {} \
    typedef decltype(StateBaseGetter##name<class>(0)) StateIDBase_##name; \
    typedef class StateIDSelf_##name

/// @brief Declares a virtual state that overrides a base state.
/// @param class The class name.
/// @param name The state name.
/// @hideinitializer
#define STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE(class, name) \
    virtual void initializeState_##name() override; \
    virtual void executeState_##name() override; \
    virtual void finalizeState_##name() override; \
    static sFStateVirtualID_c<class> StateID_##name; \
    template <typename T> static typename T::StateIDSelf_##name StateBaseGetter##name(int) {} \
    template <typename T> static sStateID_c StateBaseGetter##name(...) {} \
    typedef decltype(StateBaseGetter##name<class>(0)) StateIDBase_##name; \
    typedef class StateIDSelf_##name

/// @brief Defines a state.
/// @param class The class name.
/// @param name The state name.
/// @hideinitializer
#define STATE_DEFINE(class, name) sFStateID_c<class> class::StateID_##name( \
    #class "::StateID_" #name, \
    &class::initializeState_##name, \
    &class::executeState_##name, \
    &class::finalizeState_##name)

/// @brief Defines a virtual state.
/// @param class The class name.
/// @param name The state name.
/// @hideinitializer
#define STATE_VIRTUAL_DEFINE(class, name) \
    template <typename T> \
    static const sStateIDIf_c &baseID_##name() { \
        return T::StateID_##name; \
    } \
    template <> \
    const sStateIDIf_c &baseID_##name<sStateID_c>() { \
        return sStateID::null; \
    } \
    sFStateVirtualID_c<class> class::StateID_##name( \
        baseID_##name<class::StateIDBase_##name>(), \
        #class "::StateID_" #name, \
        &class::initializeState_##name, \
        &class::executeState_##name, \
        &class::finalizeState_##name \
    );

/// @brief Defines a virtual state.
/// @param class The class name.
/// @param name The state name.
/// @hideinitializer
#define STATE_VIRTUAL_DEFINE_INH(class, name, inherit) \
    template <typename T> \
    static const sStateIDIf_c &baseID_##name() { \
        return T::StateID_##name; \
    } \
    template <> \
    const sStateIDIf_c &baseID_##name<sStateID_c>() { \
        return sStateID::null; \
    } \
    sFStateVirtualID_c<class> class::StateID_##name( \
        baseID_##name<inherit>(), \
        #class "::StateID_" #name, \
        &class::initializeState_##name, \
        &class::executeState_##name, \
        &class::finalizeState_##name \
    );

/// @}
