#pragma once

#include <game/common/d_actor/d_actor_state.hpp>
#include <game/common/d_enemy/d_enemy_boss.hpp>
#include <game/SMachine/m_adj_value.hpp>

/// @brief The configuration for daBossDemo_c.
/// @ingroup bases
class daBossDemoAdjMembers_c {
public:
    bool mForceOtehonClear;
};

/// @brief The base class for boss battle cutscene managers.
/// @statetable
/// @ingroup bases
class daBossDemo_c : public dActorState_c {
public:
    SET_GLOBAL_DATA(daBossDemoAdjMembers_c);

    daBossDemo_c() : dActorState_c() {} ///< @copydoc dActorState_c::dActorState_c
    ~daBossDemo_c() {} ///< @copydoc dActorState_c::~dActorState_c

    virtual int create() override;
    virtual int doDelete() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual void deleteReady() override;

    STATE_VIRTUAL_FUNC_DECLARE(daBossDemo_c, Ready); ///< Ready for the boss battle cutscene to start.
    STATE_VIRTUAL_FUNC_DECLARE(daBossDemo_c, BattleStDemo); ///< In the boss battle starting cutscene.
    STATE_VIRTUAL_FUNC_DECLARE(daBossDemo_c, BattleIn); ///< In the boss battle.
    STATE_VIRTUAL_FUNC_DECLARE(daBossDemo_c, BattleEdDemo); ///< In the boss battle ending cutscene.

    /// @brief Returns to the world map and clears the course after finishing it with Super Guide.
    virtual bool abandonRetryAfterOtehonClear();

    /// @brief Returns to the world map without clearing the course after finishing it with Super Guide.
    virtual void retryAfterOtehonClear();

    virtual void startBGM() {} ///< Starts the boss battle background music.
    virtual void stopBGM() {} ///< Stops the boss battle background music.

    virtual fBaseID_e getBossID() { return mBossID; }
    virtual void setBossID(fBaseID_e bossID) { mBossID = bossID; }

    virtual BOOL checkBattleStDemo() { return false; } ///< Returns whether the boss battle start cutscene is ready to play.
    virtual BOOL checkBattleEdDemo() { return mBattleEnd; } ///< Returns whether the boss battle end cutscene is ready to play.
    virtual bool demoScroll() { return true; } ///< Returns whether the camera has finished scrolling to the boss.
    virtual dEnBoss_c *bossSearch() { return nullptr; } ///< Returns the corresponding boss actor.
    virtual void initialize() {} ///< Subclass-specific initialization code.

    void setBattleResult(); ///< Saves the star coins collected and the remaining lives of each player.
    void setMultiCourseClear(); ///< Marks the course as cleared.
    bool checkStartRetry(bool b); ///< Returns whether to show the "Want to try without Super Guide?" prompt.

    bool isRechallengeSequenceStart() const; ///< Returns whether the popup to retry the level after the boss battle should appear.

    u32 m_3d0;
    BOOL mBattleEnd; ///< Whether the boss battle has ended.
    fBaseID_e mBossID; ///< The ID of the boss actor.
};
