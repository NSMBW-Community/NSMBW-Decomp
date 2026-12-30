#pragma once
#include <game/SStandard/state/s_StateInterfaces.hpp>

/// @brief A default implementation of a state ID checker.
/// @details isNormalID() always returns true.
class sStateIDChk_c : public sStateIDChkIf_c {
public:
    sStateIDChk_c() {}
    virtual ~sStateIDChk_c() {}
    virtual bool isNormalID(const sStateIDIf_c &) const override {
        return true;
    }
};
