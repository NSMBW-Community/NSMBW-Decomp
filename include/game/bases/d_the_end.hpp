#pragma once
#include <game/common/d_base.hpp>
#include <game/common/d_lytbase.hpp>
#include <game/SStandard/state/s_State.hpp>

/**
 * @brief "THE END" text overlay
 * @ingroup bases
 * @details This is the overlay that appears on screen when the credits have ended.
 * @statetable
 */
class dTheEnd_c : public dBase_c {
public:
    /// @brief The animations used for the overlay.
    enum Anim_e {
        ANIM_IN_DRAW,
        ANIM_OUT_DRAW,
        ANIM_COUNT
    };

    dTheEnd_c(); ///< @copydoc dBase_c::dBase_c
    virtual ~dTheEnd_c(); ///< @copydoc dBase_c::~dBase_c
    virtual int create() override;
    virtual int doDelete() override;
    virtual int preExecute() override;
    virtual int execute() override;
    virtual int draw() override;

    /// @brief Loads the resources and creates the layout for the base.
    /// @return If the creation was successful.
    bool createLayout();

    STATE_FUNC_DECLARE(dTheEnd_c, OnStageWait); ///< Initial state. Switches to OnStageAnimeEndWait immediately.
    STATE_FUNC_DECLARE(dTheEnd_c, OnStageAnimeEndWait); ///< Waiting for the overlay to finish the appearing animation.
    STATE_FUNC_DECLARE(dTheEnd_c, NowDisp); ///< Showing the overlay.
    STATE_FUNC_DECLARE(dTheEnd_c, ExitAnimeEndWait); ///< Waiting for the exit animation to finish. Goes back to OnStageWait.

    LytBase_c mLayout; ///< The layout of the overlay.

    /// @brief The state manager for the overlay.
    sFStateMgr_c<dTheEnd_c, sStateMethodUsr_FI_c> mStateMgr;

    nw4r::lyt::Pane *mpRootPane; ///< The root pane of the layout.

    bool mIsCreated; ///< If the layout has been successfully created.
    bool mIsOpen; ///< If the overlay will appear.
    bool mIsExit; ///< If the overlay will be hidden.
    bool mIsAnimating; ///< If the layout is currently playing an animation.
};
