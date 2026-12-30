#include <game/wm_support/d_wm_bgm_sync.hpp>
#include <game/common/d_audio.hpp>
#include <game/common/d_wm/d_wm_lib.hpp>

bool dWmBgmSync_c::execute() {
    if (mpParam == nullptr) {
        return false;
    }

    mTriggered = false;
    if (!mDisabled) {
        if (dAudio::getBgmBeatTrg()) {
            if (mRemainingOffset > 0) {
                mRemainingOffset--;
            }
            if (mRemainingOffset == 0) {
                mBeatCount++;
            }
        }

        if (mBeatCount == mpParam->mDuration) {
            mTriggered = true;
            mBeatCount = 0;
            mFrameCount = 0.0f;
            mFramesRemaining = getTotalFrameBgmBeatTrigger();
        } else {
            mFrameCount++;
            mFramesRemaining = getTotalFrameBgmBeatTrigger() - mFrameCount;
        }
        if (dAudio::getBgmAccentSign() != 0) {
            mBgmAccent = true;
        } else {
            mBgmAccent = false;
        }
    }
    return true;
}

float dWmBgmSync_c::getAnmRate(float frameCount) {
    dAudio::getBgmTempo();
    return frameCount / getTotalFrameBgmBeatTrigger();
}

float dWmBgmSync_c::getTotalFrameBgmBeatTrigger() {
    return mpParam->mDuration * 3600.0f / dAudio::getBgmTempo();
}
