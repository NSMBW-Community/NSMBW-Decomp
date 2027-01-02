#pragma once
#include <game/common/d_cc.hpp>

class dEn_c;

class FumiCcInfo_c {
public:
    FumiCcInfo_c(dCc_c *cc1, dCc_c *cc2) : mCc1(cc1), mCc2(cc2) {}
    virtual ~FumiCcInfo_c() {}

    dCc_c *mCc1;
    dCc_c *mCc2;
};

class UniqueFumiCheckInf_c {
public:
    UniqueFumiCheckInf_c() {}
    virtual ~UniqueFumiCheckInf_c() {}
};

/// @unofficial
class FumiCheckBase_c {
public:
    FumiCheckBase_c() {}
    virtual ~FumiCheckBase_c() {}
    virtual bool operate(int &, dEn_c *, FumiCcInfo_c &);
};

class NonUniqueFumiCheck_c : public FumiCheckBase_c {
public:
    NonUniqueFumiCheck_c() {}
    virtual ~NonUniqueFumiCheck_c() {}
    bool operate(int &i, dEn_c *, FumiCcInfo_c &) override {
        i = 0;
        return false;
    }
};

class KokoopaSpFumiCheck_c : public NonUniqueFumiCheck_c {
public:
    KokoopaSpFumiCheck_c() {}
    virtual ~KokoopaSpFumiCheck_c() {}
    bool operate(int &i, dEn_c *, FumiCcInfo_c &) override;
};

class MugenComboFumiCheck_c : public FumiCheckBase_c {
public:
    MugenComboFumiCheck_c() {}
    virtual ~MugenComboFumiCheck_c() {}
    virtual bool operate(int &, dEn_c *, FumiCcInfo_c &) override;
};

class dEnFumiCheck_c {
public:
    dEnFumiCheck_c(dEn_c *owner) : m_00(0), mpFumiCheck(nullptr), mpOwner(owner) {}

    virtual ~dEnFumiCheck_c() {
        delete mpFumiCheck;
    }

    /// @unofficial
    void refresh(FumiCheckBase_c *newPtr) {
        delete mpFumiCheck;
        mpFumiCheck = newPtr;
    }

    int m_00;
    FumiCheckBase_c *mpFumiCheck;
    dEn_c *mpOwner;
};

class dEnFumiProc_c {
public:
    dEnFumiProc_c(dEn_c *owner) : mFumiCheck(owner) {}

    /// @unofficial
    void refresh(FumiCheckBase_c *newPtr) {
        mFumiCheck.refresh(newPtr);
    }

    int operate(FumiCcInfo_c &, int);

    dEnFumiCheck_c mFumiCheck;
};
