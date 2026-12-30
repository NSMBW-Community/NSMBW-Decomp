#pragma once
#include <game/SMachine/m_effect.hpp>

namespace dEf {
class followEffect_c : public mEf::effect_c {
public:
    followEffect_c() {}
    virtual ~followEffect_c() {}
};

class dLevelEffect_c : public mEf::levelEffect_c {
public:
    dLevelEffect_c() {}
    virtual ~dLevelEffect_c() {}
    virtual bool isActive() override;
};

void createPlayerEffect(int, char const *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect(int, mEf::levelEffect_c *, char const *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect(int, dEf::followEffect_c *, char const *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect_change(int, char const *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect_change(int, mEf::levelEffect_c *, char const *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
void createPlayerEffect_change(int, dEf::followEffect_c *, char const *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);

} // namespace dEf
