#pragma once

#include <game/common/d_actor/d_a_en_door.hpp>

/// @brief A regular d-pad door actor.
/// @ingroup bases
/// @paramtable
/// @statetable
/// @unofficial
class dEnDoor_c : public daEnDoor_c {
public:
    virtual bool isClosed() override;
    virtual void createMdl() override;
    virtual void initAnm() override;
    virtual void initCcData() override;
    virtual void setOpenAnm() override;
    virtual void setOpenSE() override;
    virtual void setCloseAnm() override;
    virtual void setCloseSE() override;
    virtual void setWaitAnm() override;
};
