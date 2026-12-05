#pragma once
#include <game/SMachine/m_3d.hpp>

namespace d3d {

class proc_c : public m3d::proc_c {
public:
    virtual void drawOpa() override;
    virtual void drawXlu() override;
};

} // namespace d3d
