#pragma once
#include <game/SMachine/m_allocator.hpp>
#include <game/SMachine/m_heap.hpp>

class dHeapAllocator_c : public mHeapAllocator_c {
public:
    dHeapAllocator_c();
    virtual ~dHeapAllocator_c();

    size_t adjustFrmHeap();

    EGG::FrmHeap *createFrmHeap(
        size_t size = -1,
        EGG::Heap *parent = mHeap::g_gameHeaps[mHeap::GAME_HEAP_DEFAULT],
        const char *name = nullptr,
        size_t align = 0x20
    );
};
