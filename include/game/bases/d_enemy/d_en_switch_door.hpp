#pragma once

#include <game/common/d_enemy/d_en_door.hpp>

/// @brief An event-activated d-pad door.
/// @ingroup bases
/// @paramtable
/// @statetable
/// @unofficial
class dEnSwitchDoor_c : public dEnDoor_c {
public:
    dEnSwitchDoor_c() : mIsEventActivated(FALSE) {}

    virtual int preDraw() override;

    virtual void initialize() override;
    virtual void waitProc() override;

    BOOL mIsEventActivated; ///< Whether the event ID associated to the door has been activated.
};
