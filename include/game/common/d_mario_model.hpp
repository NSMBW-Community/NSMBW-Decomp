#pragma once

#include <game/common/d_player_model.hpp>
#include <game/common/d_3d.hpp>

class dMarioMdl_c : public dPlayerMdl_c {
public:
    enum HeadType_e {
        HEAD_TYPE_HAT,
        HEAD_TYPE_NO_HAT
    };

    dMarioMdl_c(u8 modelType);
    ~dMarioMdl_c() override;

    void setHeadID(HeadType_e type);
    void _calc() override;
    void initialize() override;
    void play() override;
    void draw() override;
    void setColorType(u8 type) override;
    bool setPersonalAnm(int anmID, nw4r::g3d::ResAnmChr *outAnmChr, int) override;
    void setTexAnmType(dPyMdlBase_c::TexAnmType_e type) override; // useless override
    void updateBonusCap() override;
    void setBodyID(BodyType_e mode) override;
    float getAimMotionShareScale() override;
    void createPlayerModel() override;

    u32 m_824;
    m3d::smdl_c mCapModels[2];
    m3d::anmTexPat_c mCapPatAnm;
    u32 m_86c;
    u32 m_870;
};
