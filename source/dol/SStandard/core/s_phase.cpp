#include <game/SStandard/core/s_phase.hpp>

sPhase_c::sPhase_c(phaseMethod *methodList, u16 count) :
    mpMethodList(methodList),
    mPhaseLength(count),
    mCurrMethod(0) {
}

sPhase_c::STATUS_e sPhase_c::callMethod(void *thisPtr) {
    if (mCurrMethod >= mPhaseLength) {
        return DONE;
    }

    STATUS_e result = OK;
    while (result == OK) {
        result = (mpMethodList[mCurrMethod])(thisPtr);

        if (result == OK) {
            // Go to the next method
            mCurrMethod++;
            if (mCurrMethod >= mPhaseLength) {
                return DONE;
            }
        }
    }

    return result;
}
