#pragma once

#include <types.h>
#include <game/SMachine/m_angle.hpp>

/// @brief Utility class for managing BGM-synchronized world map animations.
/// @ingroup bases
class dWmBgmSync_c {
public:
    /// @brief Creates a new BGM sync object with default values.
    dWmBgmSync_c() :
        mBeatCount(0), mRemainingOffset(0),
        mTriggered(false), mBgmAccent(false), mDisabled(false),
        mpParam(nullptr) {}

    /// @brief The parameters for BGM synchronization.
    /// @unofficial
    struct SyncParam_s {
        s16 mDuration; ///< The number of beats in one cycle.
        s16 mOffset; ///< The number of beats to offset the trigger by.
    };

    virtual ~dWmBgmSync_c() {} ///< Destroys the BGM sync object.

    /// @brief Updates the BGM sync state, to be called every frame.
    /// @return Whether the @ref mpParam "BGM sync parameters" are configured.
    virtual bool execute();

    float getAnmRate(float frameCount); ///< Calculates the animation rate of an animation of the given frame count.
    float getTotalFrameBgmBeatTrigger(); ///< Calculates the number of frames in one cycle.

    void initialize(const SyncParam_s *param) {
        mpParam = param;
        mBeatCount = param->mDuration - 1;
        mRemainingOffset = param->mOffset;
    }

    int mBeatCount; ///< The current beat count.
    int mRemainingOffset; ///< Counts down every beat before the first trigger to offset it by the configured amount.

    bool mTriggered; ///< Whether the BGM sync has triggered this frame.
    bool mBgmAccent; ///< Whether there was an accented beat this frame.
    bool mDisabled; ///< Whether the BGM sync is disabled.

    float mFrameCount; ///< The current frame of the animation.
    float mFramesRemaining; ///< The number of frames remaining in the animation.
    const SyncParam_s *mpParam; ///< A reference to the BGM sync parameters.
};
