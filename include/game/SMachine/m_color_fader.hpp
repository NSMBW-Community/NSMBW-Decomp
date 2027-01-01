#pragma once
#include <game/SMachine/m_fader_base.hpp>

/// @brief A fader that fades a color in and out.
/// @ingroup smachine
class mColorFader_c : public mFaderBase_c {
public:
    mColorFader_c(mColor col, mFaderBase_c::EStatus status);

    virtual ~mColorFader_c();
    virtual void setStatus(EStatus status) override;
    virtual int calc() override;
    virtual void draw() override;

private:
    u8 mAspectRatio; ///< The screen's aspect ratio. 0 = 4:3, 1 = 16:9.
};
