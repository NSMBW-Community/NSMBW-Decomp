#pragma once
#include <types.h>
#include <game/SMachine/m_vec.hpp>

class dWmConnect_c {
public:
    struct Pnt_s {
        u32 m_00;
        char name[8];
        nw4r::math::VEC3 pos;
    };

    Pnt_s *GetPointFromIndex(int);

    u8 mPad[0x3f08];
};
