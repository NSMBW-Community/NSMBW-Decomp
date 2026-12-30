#pragma once
#include <game/common/d_base.hpp>
#include <game/common/d_2d.hpp>
#include <game/common/d_SmallScore.hpp>
#include <game/SMachine/m_adj_value.hpp>
#include <constants/game_constants.h>

/// @brief The configuration for dSmallScoreManager_c.
/// @ingroup bases
class dSSMAdjMembers_c {
public:
    u8 mUnk[12];
    float mSmallScoreSize_4_3_X, mSmallScoreSize_4_3_Y;
    float mSmallScoreSize_16_9_X, mSmallScoreSize_16_9_Y;
    float mSmallGoalScoreSize_4_3_X, mSmallGoalScoreSize_4_3_Y;
    float mSmallGoalScoreSize_16_9_X, mSmallGoalScoreSize_16_9_Y;
    float mScissorSizeX, mScissorSizeY;
};

/// @brief A manager for the small score popups.
/// @details See also dSmallScore_c.
/// @ingroup bases
class dSmallScoreManager_c : public dBase_c {
public:
    SET_GLOBAL_DATA(dSSMAdjMembers_c);

    dSmallScoreManager_c(); ///< @copydoc fBase_c::fBase_c
    virtual ~dSmallScoreManager_c(); ///< @copydoc fBase_c::~fBase_c

    virtual int create() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual int doDelete() override;

    /// @brief Creates a blue small score popup.
    /// @param pos The position of the popup.
    /// @param popupType The type of popup to create. A value from dSmallScore_c::POPUP_TYPE_e.
    /// @param playerType The player type. A value from daPyLabel::Type_e.
    void CreateBlueNumber(const mVec3_c &pos, int popupType, int playerType);

    /// @brief Creates a red number popup.
    /// @param pos The position of the popup.
    /// @param playerType The player type. A value from daPyLabel::Type_e.
    void CreateRedNumber(const mVec3_c &pos, int playerType);

    /// @brief Creates a small score popup.
    /// @param pos The position of the popup.
    /// @param popupType The type of popup to create. A value from dSmallScore_c::POPUP_TYPE_e.
    /// @param playerType The player type. A value from daPyLabel::Type_e.
    void CreateSmallScore(const mVec3_c &pos, int popupType, int playerType);

    /// @brief Creates a goal score popup.
    /// @param pos The position of the popup.
    /// @param popupType The type of popup to create. A value from dSmallScore_c::POPUP_TYPE_e.
    /// @param playerType The player type. A value from daPyLabel::Type_e.
    void CreateGoalScore(const mVec3_c &pos, int popupType, int playerType);

    /// @brief Updates the position of a goal score popup.
    /// @param pos The new position.
    /// @param playerType The player type. A value from daPyLabel::Type_e.
    void GoalScoreExecute(const mVec3_c &pos, int playerType);

private:
    u8 m_70[4]; ///< @unused
    d2d::ResAccMultLoader_c mResLoader; ///< The resource loader for the layout.
    dSmallScore_c mSmallScores[SMALL_SCORE_COUNT]; ///< The regular small score popups.
    dSmallScore_c mGoalScores[PLAYER_COUNT]; ///< The goal score popups.
    int mSmallScoresIdx; ///< The next free index in #mSmallScores.
    int mGoalScoresIdx; ///< The next free index in #mGoalScores.

public:
    static dSmallScoreManager_c *m_instance; ///< The instance of the small score manager.

    static const float c_SMALL_SCORE_SIZE_4_3_X, c_SMALL_SCORE_SIZE_4_3_Y;
    static const float c_SMALL_SCORE_SIZE_16_9_X, c_SMALL_SCORE_SIZE_16_9_Y;
    static const float c_SMALL_GOAL_SCORE_SIZE_4_3_X, c_SMALL_GOAL_SCORE_SIZE_4_3_Y;
    static const float c_SMALL_GOAL_SCORE_SIZE_16_9_X, c_SMALL_GOAL_SCORE_SIZE_16_9_Y;
    static const float c_SCISSOR_SIZE_X, c_SCISSOR_SIZE_Y;
};
