#include <game/SMachine/m_sphere.hpp>
#include <game/SMachine/m_mtx.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

class dWmViewClip_c {
public:
    void set(float, float, float, float, const mMtx_c &);
    bool CheckClipSphere(const mSphere_c *);

    u8 pad[0xF4];
};

class dWCamera_c {
public:
    char pad[0x4e0];
    mVec3_c m_4e0;
    mVec3_c m_4ec;
    dWmViewClip_c mViewClip; ///< The camera's view clip.
    float m_5EC;
    u32 m_5F0;
    mVec3_c *m_5F4;
    char pad2[0xC];
    int m_604;
    int m_608;
    char pad3[0x18];
    u8 m_624;
    char pad4[0xf7];
    const float *m_71C;

    static dWCamera_c *m_instance; ///< The instance of the camera.
};
