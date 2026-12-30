#pragma once
#include <game/common/d_dvd.hpp>
#include <game/SMachine/m_2d/resource.hpp>
#include <game/SMachine/m_allocator.hpp>
#include <lib/egg/core/eggHeap.h>
#include <nw4r/lyt.h>

namespace d2d {

class ResAccMult_c : public m2d::ResAccIf_c {
    class InternalAccessor : public nw4r::lyt::ArcResourceAccessor {
    public:
        virtual void *GetResource(u32 type, const char *name, size_t *size) override;
        virtual nw4r::ut::Font *GetFont(const char *name) override;
    };

public:
    ResAccMult_c();
    virtual ~ResAccMult_c();
    virtual void creater() override;

    void *getResource(u32, const char *);

    InternalAccessor mInternalAccessor;
};

class ResAccMultLoader_c : public ResAccMult_c {
public:
    ResAccMultLoader_c();
    virtual ~ResAccMultLoader_c();

    bool requestEx(const char *name, int allocDirection);
    bool request(const char *name);
    bool remove();

    static bool create(EGG::Heap *heap, u32 size);

private:
    void *mpResource;
    dDvd::loader_c mLoader;

    static mAllocator_c *ms_res_allocator;
};

} // namespace d2d
