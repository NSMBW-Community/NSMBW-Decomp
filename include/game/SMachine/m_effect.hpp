#pragma once
#include <lib/nw4r/ef.h>
#include <lib/egg/util/eggEffect.hpp>
#include <game/SMachine/m_vec.hpp>
#include <game/SMachine/m_mtx.hpp>

namespace mEf {

class effect_c : public EGG::Effect {
public:
    typedef void CallbackFunc(nw4r::ef::Particle *, u32);

    effect_c() {}

    virtual void reset() override;
    virtual bool createEffect(const char *, int);
    virtual bool createEffect(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);
    virtual bool createEffect(const char *, u32, const mMtx_c *);
    virtual void createEffectCallBack(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *, CallbackFunc *, u32);
    virtual void createEffectCallBack(const char *, u32, const mMtx_c *, CallbackFunc *, u32);
    virtual bool follow(const mVec3_c *, const mAng3_c *, const mVec3_c *);
    virtual bool follow(const mMtx_c *);

    void copyExEffectParam();
};

class levelEffect_c : public effect_c {
public:
    levelEffect_c() : m_114(0), m_118(0), m_11c(0), m_11d(0), m_120(0), m_124(0) {}
    virtual ~levelEffect_c() { cleanup(); }

    virtual void fade() override;
    virtual void kill() override;
    virtual void update() override;
    virtual bool createEffect(const char *, int) override;
    virtual bool createEffect(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *) override;
    virtual bool createEffect(const char *, u32, const mMtx_c *) override;
    virtual void createEffectCallBack(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *, CallbackFunc *, u32) override;
    virtual void createEffectCallBack(const char *, u32, const mMtx_c *, CallbackFunc *, u32) override;
    virtual bool follow(const mVec3_c *, const mAng3_c *, const mVec3_c *) override;
    virtual bool follow(const mMtx_c *) override;
    virtual bool isActive();

    void cleanup();

    u32 m_114, m_118;
    u8 m_11c, m_11d;
    u32 m_120, m_124;
};

class levelOneEffect_c : public levelEffect_c {
public:
    levelOneEffect_c() { reset(); }
    ~levelOneEffect_c() {}

    virtual void reset() override;
    virtual bool createEffect(const char *, int) override;
    virtual bool createEffect(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *) override;
    virtual bool createEffect(const char *, u32, const mMtx_c *) override;

    float mEmissionRateMaybe;
    nw4r::ef::EmitterInheritSetting mSetting;
};

bool createEffect(const char *, u32, const mVec3_c *, const mAng3_c *, const mVec3_c *);

} // namespace mEf
