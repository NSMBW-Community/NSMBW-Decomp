#pragma once

#include <game/SMachine/m_effect.hpp>
#include <game/SMachine/m_vec.hpp>

namespace dEf {

void createEffect_change(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect(int, mEf::levelEffect_c *, const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect_change(int, mEf::levelEffect_c *, const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);

} // namespace dEf
