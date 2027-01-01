#include <game/SMachine/m_heap.hpp>
#include <constants/sjis_constants.h>

u8 mHeap::g_DefaultGameHeapId = GAME_HEAP_MEM1;
const char *const mHeap::s_GameHeapNames[GAME_HEAP_COUNT] = {
    nullptr,
    GAME_HEAP_1_NAME,
    GAME_HEAP_2_NAME,
};

EGG::Heap *mHeap::s_SavedCurrentHeap;

EGG::ExpHeap *mHeap::g_gameHeaps[GAME_HEAP_COUNT];
EGG::ExpHeap *mHeap::g_archiveHeap;
EGG::ExpHeap *mHeap::g_commandHeap;
EGG::ExpHeap *mHeap::g_dylinkHeap;
EGG::AssertHeap *mHeap::g_assertHeap;

EGG::ExpHeap *mHeap::createHeap(size_t size, EGG::Heap *parent, const char *name) {
    EGG::ExpHeap *heap = EGG::ExpHeap::create(size, parent, MEM_HEAP_OPT_CAN_LOCK);
    if (heap != nullptr) {
        heap->setAllocMode(MEM_EXP_HEAP_ALLOC_FAST);
        if (name != nullptr) {
            heap->setName(name);
        }
    } else {
        parent->dump();
    }

    return heap;
}

void mHeap::saveCurrentHeap() {
    s_SavedCurrentHeap = EGG::Heap::getCurrentHeap();
}

void mHeap::restoreCurrentHeap() {
    s_SavedCurrentHeap->becomeCurrentHeap();
    s_SavedCurrentHeap = nullptr;
}

EGG::FrmHeap *mHeap::createFrmHeapToCurrent(size_t size, EGG::Heap *parent, const char *name, u32 align, AllocOptBit_t opt) {
    EGG::FrmHeap *heap = createFrmHeap(size, parent, name, align, opt);
    if (heap != nullptr) {
        s_SavedCurrentHeap = setCurrentHeap(heap);
    }

    return heap;
}

EGG::Heap *mHeap::createGameHeap(int idx, size_t size, EGG::Heap *parent) {
    if (!isValidGameHeapId(idx)) {
        return nullptr;
    }

    g_gameHeaps[idx] = createHeap(size, parent, s_GameHeapNames[idx]);
    if (idx == g_DefaultGameHeapId) {
        g_gameHeaps[GAME_HEAP_DEFAULT] = g_gameHeaps[idx];
    }

    return g_gameHeaps[idx];
}

EGG::Heap *mHeap::createGameHeap1(size_t size, EGG::Heap *parent) {
    return createGameHeap(GAME_HEAP_MEM1, size, parent);
}

EGG::Heap *mHeap::createGameHeap2(size_t size, EGG::Heap *parent) {
    return createGameHeap(GAME_HEAP_MEM2, size, parent);
}

EGG::Heap *mHeap::createArchiveHeap(size_t size, EGG::Heap *parent) {
    g_archiveHeap = createHeap(size, parent, ARCHIVE_HEAP_NAME);
    return g_archiveHeap;
}

EGG::Heap *mHeap::createCommandHeap(size_t size, EGG::Heap *parent) {
    g_commandHeap = createHeap(size, parent, COMMAND_HEAP_NAME);
    return g_commandHeap;
}

EGG::Heap *mHeap::createDylinkHeap(size_t size, EGG::Heap *parent) {
    g_dylinkHeap = createHeap(size, parent, DYLINK_HEAP_NAME);
    return g_dylinkHeap;
}

EGG::Heap *mHeap::createAssertHeap(EGG::Heap *parent) {
    const char *heapName = ASSERT_HEAP_NAME;
    size_t size = EGG::AssertHeap::getMinSizeForCreate();
    g_assertHeap = EGG::AssertHeap::create(size, parent);
    g_assertHeap->setName(heapName);
    return g_assertHeap;
}
