#pragma once

#include <game/SMachine/m_3d/scn_leaf.hpp>
#include <game/SMachine/m_3d/bmdl.hpp>
#include <nw4r/g3d.h>

namespace m3d {

class proc_c : public scnLeaf_c {
public:
    virtual ~proc_c() {}

    virtual scnLeaf_c::leafType_e getType() const override { return scnLeaf_c::TYPE_PROC; };

    virtual void drawOpa();
    virtual void drawXlu();

    bool create(mAllocator_c *allocator, size_t *size);
};

void proc_c_drawProc(nw4r::g3d::ScnProc *proc, bool drawOpa);

} // namespace m3d
