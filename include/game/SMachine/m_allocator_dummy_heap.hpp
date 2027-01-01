#pragma once
#include <types.h>
#include <lib/egg/core/eggHeap.h>

/// @brief A non-functional heap to be used when mHeapAllocator_c
/// does not have a proper heap.
/// @ingroup smachine
class mAllocatorDummyHeap_c : public EGG::Heap {
public:
    mAllocatorDummyHeap_c();
    virtual ~mAllocatorDummyHeap_c();

    virtual EHeapKind getHeapKind() const override;

    virtual void initAllocator(EGG::Allocator *allocator, s32 alignment) override;

    virtual void *alloc(size_t bytes, s32 alignment) override;
    virtual void free(void *ptr) override;

    virtual void destroy() override;
    virtual int resizeForMBlock(void *ptr, size_t newSize) override;

    virtual u32 getTotalFreeSize() override;
    virtual size_t getAllocatableSize(s32 alignment) override;
    virtual size_t adjust() override;

    static void *AllocatorAllocForDummyHeap(MEMAllocator *, size_t);
    static void AllocatorFreeForDummyHeap(MEMAllocator *, void *);

    static mAllocatorDummyHeap_c *getInstance();

    static mAllocatorDummyHeap_c *m_instance;
};
