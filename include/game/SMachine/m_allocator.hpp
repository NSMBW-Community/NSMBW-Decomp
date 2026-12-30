#pragma once
#include <types.h>
#include <game/SMachine/m_heap.hpp>
#include <lib/egg/core/eggAllocator.h>

/// @brief An allocator class that wraps an EGG:Allocator.
/// @ingroup smachine
class mAllocator_c : public EGG::Allocator {
public:
    mAllocator_c(); ///< Constructs a new allocator.
    virtual ~mAllocator_c(); ///< Destroys the allocator.

    virtual void *alloc(size_t size) override;
    virtual void free(void *ptr) override;

    bool attach(EGG::Heap *heap, int alignment);

    static void init(EGG::Heap *heap);
};

/// @brief An allocator with some helper functions that manage the heap
/// from which it allocates memory.
/// @ingroup smachine
class mHeapAllocator_c : public mAllocator_c {
public:
    mHeapAllocator_c(); ///< Constructs a new heap allocator.
    virtual ~mHeapAllocator_c(); ///< Destroys the heap allocator.

    bool createFrmHeap(size_t size, EGG::Heap *parent, const char *name, u32 align, mHeap::AllocOptBit_t opt);
    bool createFrmHeapToCurrent(size_t size, EGG::Heap *parent, const char *name, u32 align, mHeap::AllocOptBit_t opt);

    void destroyHeap(); ///< Destroys the underlying heap and replaces it with the dummy heap.
    size_t adjustFrmHeap();
    size_t adjustFrmHeapRestoreCurrent();
};
