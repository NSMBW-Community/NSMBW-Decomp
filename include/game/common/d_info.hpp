#pragma once
#include <types.h>
#include <game/common/d_cyuukan.hpp>
#include <game/common/d_wm/d_wm_en_path.hpp>
#include <game/SMachine/m_vec.hpp>
#include <constants/game_constants.h>

class dInfo_c {
public:
    /// @unofficial
    enum GameMode_e {
        GAME_MODE_NORMAL,
        GAME_MODE_SUPER_GUIDE,
        GAME_MODE_TITLE,
        GAME_MODE_TITLE_REPLAY,
        GAME_MODE_HINT_MOVIE
    };

    struct StartGameInfo_s {
        u32 mReplayDuration;
        u8 mMovieType;
        u8 mEntrance;
        u8 mArea;
        bool mIsReplay;
        GameMode_e mGameMode;
        u8 mWorld1;
        u8 mLevel1;
        u8 mWorld2;
        u8 mLevel2;
    };

    /// @unofficial
    /// @todo Fill out this enum.
    enum GAME_FLAG_e {
        GAME_FLAG_DISABLE_ACTOR_CREATE = BIT_FLAG(0), ///< Disables map actor creation.
        GAME_FLAG_MULTIPLAYER_MODE = BIT_FLAG(4), ///< Whether the game is in a multiplayer mode.
        GAME_FLAG_IS_FREE_MODE = BIT_FLAG(5), ///< Whether the game is in Free Mode.
        GAME_FLAG_IS_COIN_BATTLE = BIT_FLAG(6), ///< Whether the game is in Coin Battle mode.
        GAME_FLAG_AUTO_SKIP = BIT_FLAG(19), ///< Whether to automatically skip the Wii strap and controller information screens.
        GAME_FLAG_31 = BIT_FLAG(31),
    };

    struct enemy_s {
        int mSubworld;
        int mPathIndex;
        dWmEnPath_c::PathDir_e mWalkDirection;
        bool m_0c;
    };

    dInfo_c();

    void GetMapEnemyInfo(int, int, enemy_s &);
    void SetMapEnemyInfo(int, int, int, int);
    void SetMapEnemyWalkDir(int, int, dWmEnPath_c::PathDir_e);

    void startGame(const dInfo_c::StartGameInfo_s &);

    u8 getCourse() const { return m_startGameInfo.mLevel1; }
    u8 getWorld() const { return m_startGameInfo.mWorld1; }
    dCyuukan_c *getCyuukan() { return &mCyuukan; }

    static dInfo_c *getInstance() { return m_instance; }

    char pad1[0x8];
    dCyuukan_c mCyuukan;
    int mCurrentCourseWorld;
    int mCurrentCourseNo;
    int mCurrentCourseNode;
    char pad2[0xc];
    int m_54;
    u8 pad3[0x4];
    int mStartPointKinokoHouseKind;
    int m_60;
    u8 pad4[0x8];
    bool m_6c;
    u8 pad5[0x2c];
    int m_9c;
    u8 pad6[0x2e4];
    int mCharIDs[PLAYER_COUNT];
    bool mIsWorldSelect; ///< Whether the World Select Menu is being displayed.
    u8 pad7[0x1e];
    bool mClearCyuukan; ///< Clear the checkpoint data if this is @p true. @decompnote{Used for the backdoor entrance of 7-Castle.}
    int mDisplayCourseWorld;
    int mDisplayCourseNum;
    u8 pad8[0x14];
    int mTextBoxMessageGroup;
    int mTextBoxMessageID;
    u8 pad9[0x1];
    bool mExtensionAttached;
    u8 m_3da;
    u8 pad10[0x7];
    int mCourseSelectPageNum;
    int mCourseSelectIndexInPage;
    u8 pad11[0x706];
    int m_af4;
    u8 pad12[0x4];
    u8 m_afc;
    u8 pad13[0x1];
    bool mFukidashiActionPerformed[PLAYER_COUNT][0x16];
    u32 pad14;

    static dInfo_c *m_instance;
    static u32 mGameFlag; ///< See GAME_FLAG_e
    static StartGameInfo_s m_startGameInfo;
};
