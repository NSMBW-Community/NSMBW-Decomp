#pragma once

#include <lib/egg/core/eggSystem.h>

namespace EGG {

class GraphicsFifo {
public:
    static void create(u32 size, EGG::Heap *heap);
};

} // namespace EGG
