#pragma once

#include <game/common/d_base.hpp>

/// @brief An actor that is always placed last in the actor list.
/// @ingroup bases
class dLastActor_c : public dBase_c {
public:
    dLastActor_c() {} ///< @copydoc dBase_c::dBase_c
    virtual ~dLastActor_c(); ///< @copydoc dBase_c::~dBase_c

    virtual int create() override;
    virtual int doDelete() override;
    virtual int execute() override;
    virtual int draw() override;
};
