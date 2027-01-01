#pragma once
#include <game/SStandard/state/s_StateInterfaces.hpp>

/// @brief A generic implementation of a state ID.
/// @details It simply contains a name string and a unique number.
/// @ingroup state
class sStateID_c : public sStateIDIf_c {
public:
    class NumberMemo_c {
    public:
        NumberMemo_c() : curr(0) {}
        u32 get() {
            curr++;
            return curr;
        }
        u32 curr;
    };

    sStateID_c(const char *name);
    virtual ~sStateID_c();

    virtual bool isNull() const override;
    virtual bool isEqual(const sStateIDIf_c &other) const override;

    virtual int operator==(const sStateIDIf_c &other) const override;
    virtual int operator!=(const sStateIDIf_c &other) const override;

    virtual bool isSameName(const char *name) const override;
    virtual const char *name() const override;
    virtual u32 number() const override;

protected:
    const char *mpName; ///< The name of this state ID.
    u32 mNumber; ///< The number of this state ID.

    static NumberMemo_c sm_numberMemo; ///< Used to give each state a unique number.
};

namespace sStateID {

/// @ingroup state
extern sStateID_c null; ///< A null state instance.

} // namespace sStateID
