#pragma once
#include <game/common/d_base.hpp>
#include <game/common/d_lytbase.hpp>

/**
 * @brief The screen overlay for Hint Movies.
 * @ingroup bases
 * @details This is the border that appears around the screen during Hint Movies. It's
 * spawned automatically by the stage scene (dScStage_c) when the game is in the Hint
 * Movie mode.
 */
class dModelPlayGuide_c : public dBase_c {
public:
    dModelPlayGuide_c(); ///< @copydoc dBase_c::dBase_c
    virtual ~dModelPlayGuide_c(); ///< @copydoc dBase_c::~dBase_c
    virtual int create() override;
    virtual int doDelete() override;
    virtual int preExecute() override;
    virtual int execute() override;
    virtual int draw() override;

    /// @brief Loads the resources and creates the layout for the base.
    /// @return If the creation was successful.
    bool createLayout();

    LytBase_c mLayout; ///< The layout of the overlay.
    nw4r::lyt::Pane *mpRootPane; ///< The root pane of the layout.
    bool mIsCreated; ///< If the layout has been successfully created.
};
