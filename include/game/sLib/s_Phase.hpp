#pragma once
#include <types.h>

/// @brief A phase is a list of methods to be called in order.
/// @ingroup slib
class sPhase_c {
public:
    /// @brief Return value of a phase method and callMethod().
    /// @unofficial
    enum STATUS_e {
        WAIT, ///< Do not proceed to the next method in the phase.
        OK, ///< Proceed to the next method in the phase.
        DONE ///< The phase is done.
    };
    typedef STATUS_e (*phaseMethod)(void *);

    /**
     * @brief Constructs a new phase with a given method list.
     * @unofficial
     *
     * @param methodList The list of methods in the phase.
     * @param count The length of the method list.
     */
    sPhase_c(phaseMethod *methodList, u16 count);
    /**
     * @brief Executes the phase until the end is reached or a method returns STATUS_e::WAIT.
     *
     * @param thisPtr A pointer to the owner.
     * @return STATUS_e::WAIT if the phase is not done yet, and STATUS_e::DONE if the phase is finished.
     */
    STATUS_e callMethod(void *thisPtr);

    phaseMethod *mpMethodList; ///< The method list.
    u16 mPhaseLength; ///< The length of the method list.
    u16 mCurrMethod; ///< The index of the method to execute.
};
