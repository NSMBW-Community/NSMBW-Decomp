#pragma once
#include <types.h>
#include <lib/egg/core/eggHeap.h>
#include <revolution/MEM.h>

namespace EGG {
    class Allocator : public MEMAllocator {
    public:
        Allocator(Heap *h, s32 l);

        virtual ~Allocator();
        virtual void *alloc(u32);
        virtual void free(void *);

    public:
        EGG::Heap *mpHeap;
        int mAlign;
    };
}
