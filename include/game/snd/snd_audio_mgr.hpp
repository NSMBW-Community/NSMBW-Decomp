#pragma once
#include <types.h>
#include <lib/nw4r/snd.h>

class SndAudioMgr {
public:
    void startSystemSe(u32 soundID, u32 remotePlayer);
    void startSystemSe(uint soundID, u32 remotePlayer);
    void holdSystemSe(uint soundID, u32 remotePlayer);

    // Inline to resolve ambiguity if a SOUND_e value is passed
    void startSystemSe(int soundID, u32 remotePlayer) {
        startSystemSe((uint) soundID, remotePlayer);
    }

    u32 get3DCtrlFlag(u32);
    void setSoundPosition(nw4r::snd::SoundHandle *p, const nw4r::math::VEC2 &pos);

    u8 mPad1[0x100];
    nw4r::snd::SoundArchive *mpSndArc;
    u8 mPad2[0x4b8];
    nw4r::snd::SoundArchivePlayer &mArcPlayer;

public:
    static SndAudioMgr *sInstance;
};
