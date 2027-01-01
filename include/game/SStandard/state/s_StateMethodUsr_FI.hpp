#pragma once
#include <game/SStandard/state/s_StateMethod.hpp>

/// @brief An extension to sStateMethod_c that implements the remaining abstract methods.
/// @decompnote{Name might mean "Functionality implementation".}
/// @ingroup state
class sStateMethodUsr_FI_c : public sStateMethod_c {
public:
    sStateMethodUsr_FI_c(sStateIDChkIf_c &checker, sStateFctIf_c &factory, const sStateIDIf_c &initialState);
    virtual ~sStateMethodUsr_FI_c() {}

    virtual int initializeStateLocalMethod() override;
    virtual void executeStateLocalMethod() override;
    virtual void finalizeStateLocalMethod() override;
    virtual void changeStateLocalMethod(const sStateIDIf_c &newStateID) override;
};
