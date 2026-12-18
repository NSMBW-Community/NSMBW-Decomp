#include <game/mLib/m_heap.hpp>

u16 mHeap::GetOptFlag(AllocOptBit_t opt) {
    u16 ret = OPT_NONE;

    if (opt & OPT_CLEAR_ALLOC) {
        ret = MEM_HEAP_OPT_CLEAR_ALLOC;
    }

    if (opt & OPT_DEBUG_FILL) {
        ret |= MEM_HEAP_OPT_DEBUG_FILL;
    }

    if (opt & OPT_THREAD_SAFE) {
        ret |= MEM_HEAP_OPT_CAN_LOCK;
    }

    return ret;
}

EGG::Heap *mHeap::setCurrentHeap(EGG::Heap *heap) {
    return heap->becomeCurrentHeap();
}

EGG::ExpHeap *mHeap::createExpHeap(size_t size, EGG::Heap *parent, const char *name, ulong align, AllocOptBit_t opt) {
    if (parent == nullptr) {
        parent = EGG::Heap::getCurrentHeap();
    }

    if (align < 0x20) {
        align = 0x20;
    }

    if (size != -1) {
        size = expHeapCost(size, align);
    } else {
        size = parent->getAllocatableSize(align);
    }

    void *buffer = parent->alloc(size, align);
    EGG::ExpHeap *heap = nullptr;

    if (buffer != nullptr) {
        heap = EGG::ExpHeap::create(buffer, size, GetOptFlag(opt));
        if (heap == nullptr) {
            parent->free(buffer);
        } else if (name != nullptr) {
            heap->setName(name);
        }
    }

    return heap;
}

size_t mHeap::expHeapCost(size_t size, ulong align) {
    return size + nw4r::ut::RoundUp<size_t>(sizeof(EGG::ExpHeap) + MEM_EXP_HEAP_HEAD_SIZE, align);
}

EGG::FrmHeap *mHeap::createFrmHeap(size_t size, EGG::Heap *parent, const char *name, ulong align, AllocOptBit_t opt) {
    if (parent == nullptr) {
        parent = EGG::Heap::getCurrentHeap();
    }

    if (align < 0x20) {
        align = 0x20;
    }

    if (size != -1) {
        size = frmHeapCost(size, align);
    } else {
        size = parent->getAllocatableSize(align);
    }

    void *buffer = parent->alloc(size, align);
    EGG::FrmHeap *heap = nullptr;

    if (buffer != nullptr) {
        heap = EGG::FrmHeap::create(buffer, size, GetOptFlag(opt));
        if (heap == nullptr) {
            parent->free(buffer);
        } else if (name != nullptr) {
            heap->setName(name);
        }
    }

    return heap;
}

void mHeap::destroyFrmHeap(EGG::FrmHeap *heap) {
    if (heap != nullptr) {
        heap->destroy();
    }
}

size_t mHeap::adjustFrmHeap(EGG::FrmHeap *heap) {
    size_t totalFreeSpace = 0;

    if (heap != nullptr) {
        size_t freeSpace = heap->adjust();
        size_t minCost = frmHeapCost(0, 4);
        if (freeSpace >= minCost) {
            totalFreeSpace = freeSpace - minCost;
        }
    }

    return totalFreeSpace;
}

size_t mHeap::frmHeapCost(size_t size, ulong align) {
    return size + nw4r::ut::RoundUp<size_t>(sizeof(EGG::FrmHeap) + MEM_FRM_HEAP_HEAD_SIZE, align);
}

EGG::UnitHeap *mHeap::createUntHeap(size_t size, ulong count, EGG::Heap *parent, const char *name, ulong align, AllocOptBit_t opt) {
    if (parent == nullptr) {
        parent = EGG::Heap::getCurrentHeap();
    }

    if (align < 0x20) {
        align = 0x20;
    }

    size_t totalSize = untHeapCost(size, count, align);
    EGG::UnitHeap *heap = nullptr;
    void *buffer = parent->alloc(totalSize, align);

    if (buffer != nullptr) {
        heap = EGG::UnitHeap::create(buffer, totalSize, size, align, GetOptFlag(opt));
        if (heap == nullptr) {
            parent->free(buffer);
        } else if (name != nullptr) {
            heap->setName(name);
        }
    }

    return heap;
}

size_t mHeap::untHeapCost(size_t size, ulong count, ulong align) {
    return EGG::UnitHeap::calcHeapSize(size, count, align);
}
