#pragma once
#include <game/bases/d_a_wm_kinoko_base.hpp>

class daWmKinoko1Up_c : public daWmKinokoBase_c {
public:
    daWmKinoko1Up_c(); ///< @copydoc daWmKinokoBase_c::daWmKinokoBase_c
    ~daWmKinoko1Up_c(); ///< @copydoc daWmKinokoBase_c::~daWmKinokoBase_c

    virtual void vf_78();
    virtual void vf_7c();

    virtual void setResNames();
    virtual const char *getNodeName() { return "cobKinoko1up"; }

    u32 mUnk290; ///< @unused
};

class daWmKinokoRed_c : public daWmKinokoBase_c {
public:
    daWmKinokoRed_c(); ///< @copydoc daWmKinokoBase_c::daWmKinokoBase_c
    ~daWmKinokoRed_c(); ///< @copydoc daWmKinokoBase_c::~daWmKinokoBase_c

    virtual void vf_78() {}
    virtual void vf_7c() {}

    virtual void setResNames();
    virtual const char *getNodeName();
};

class daWmKinokoStar_c : public daWmKinokoBase_c {
public:
    daWmKinokoStar_c(); ///< @copydoc daWmKinokoBase_c::daWmKinokoBase_c
    ~daWmKinokoStar_c(); ///< @copydoc daWmKinokoBase_c::~daWmKinokoBase_c

    virtual void vf_78() {}
    virtual void vf_7c() {}

    virtual void setResNames();
    virtual const char *getNodeName();

    u32 mUnk290; ///< @unused
};
