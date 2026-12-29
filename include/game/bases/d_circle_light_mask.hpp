#pragma once
#include <game/mLib/m_vec.hpp>
#include <game/bases/d_heap_allocator.hpp>

namespace dMask {
    enum TexName_e {
        TEX_NAME_0,
        TEX_NAME_1,
        TEX_NAME_2,
        TEX_NAME_3
    };
};

class dLightMask_c {
public:
    virtual u32 create(mHeapAllocator_c *, dMask::TexName_e) = 0;
    virtual u32 execute() = 0;
    virtual u32 draw() = 0;
};

class dCircleLightMask_c : public dLightMask_c {

public:
    dCircleLightMask_c() { reset(); };
    virtual ~dCircleLightMask_c() {}

    virtual u32 create(mHeapAllocator_c *, dMask::TexName_e) override;
    virtual u32 execute() override;
    virtual u32 draw() override;

    void reset() {
        mRadius = 0.0f;
        mMask = nullptr;
        mQuad = nullptr;
    }

    void set(float x, float y, float z, float radius) {
        mPos = mVec3_c(x, y, z);
        mRadius = radius;
    }

    mVec3_c mPos;
    float mRadius;
    void * mMask; // actually a dMask_c *
    void * mQuad; // actually a quad_c *
};
