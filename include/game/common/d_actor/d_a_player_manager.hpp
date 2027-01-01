#pragma once
#include <game/bases/d_actor/d_a_player.hpp>
#include <game/bases/d_actor/d_a_yoshi.hpp>
#include <game/common/d_actor/d_a_player_demo_manager.hpp>
#include <game/common/d_player_effect_manager.hpp>
#include <game/common/d_attention.hpp>
#include <game/common/d_player_model_manager.hpp>
#include <game/common/d_multi_manager.hpp>
#include <constants/game_constants.h>

/// @brief Manages player-related game state.
/// @ingroup bases
class daPyMng_c {
public:
    /// @brief BGM state flags.
    /// @unofficial
    enum BgmStateFlags_e {
        BGM_STATE_STAR = BIT_FLAG(0), ///< A star power-up is active.
        BGM_STATE_YOSHI = BIT_FLAG(1), ///< A player is riding a Yoshi.
        BGM_STATE_LAST_ALIVE = BIT_FLAG(2), ///< Only one player is alive.
    };

    /**
     * @brief Spawns a Yoshi.
     * @param pos The spawn position.
     * @param color The Yoshi's color.
     * @param player The player riding the Yoshi. Can be @p nullptr.
     * @return The created Yoshi, or @p nullptr if it could not be created.
     */
    static daYoshi_c *createYoshi(mVec3_c &pos, int color, dAcPy_c *player);

    static void initGame(); ///< Initializes the entire player state.
    static void initStage(); ///< Initializes the per-stage player state.
    static void exitStage(); ///< To be called after destructing the stage. @decompnote{Does nothing}.
    static void courseIn(); ///< Spawns in the players.
    static void setDefaultParam(); ///< Initializes the player references, lives, coins and score.

    /**
     * @brief Gets the position at which players spawn for an entrance.
     * @param fileIdx The course file containing the entrance.
     * @param gotoNo The entrance ID.
     * @return The spawn position.
     */
    static mVec3_c getPlayerSetPos(u8 fileIdx, u8 gotoNo);

    static u8 getPlayerCreateAction(); ///< Gets the entrance type the players spawn at.

    /**
     * @brief Spawns a player if the player number is meant to be created.
     * @param num The player number.
     * @param pos The spawn position.
     * @param createAction The entrance type.
     * @param dir The direction the player faces.
     * @return Whether the player was spawned.
     */
    static bool create(int num, mVec3_c *pos, int createAction, u8 dir);

    static void createCourseInit(); ///< Spawns all players at the current entrance.

    /**
     * @brief Spawns a Rescue Toad in the first free player slot.
     * @param pos The spawn position.
     * @param powerup The Rescue Toad's power-up.
     * @param isFall @p false for jumping out of a block, @p true for falling downwards out of the block.
     * @return Whether the Rescue Toad was spawned.
     */
    static bool createPlayerBlockJump(mVec3_c &pos, daPyLabel::Mode_e powerup, bool isFall);

    /**
     * @brief Sets up a player slot so that a Rescue Toad is spawned in it.
     * @details This is also used to carry the Rescue Toad over to the next scene.
     * @param powerup The Rescue Toad's power-up.
     * @param plrNo The player number.
     */
    static void entryItemKinopio(daPyLabel::Mode_e powerup, int plrNo);

    static void update(); ///< To be called every frame.

    /// @brief Checks whether a player is active and allowed to pause the game.
    static bool isPlayerPauseEnable(s8 plrNo);

    static void setPlayer(int plrNo, dAcPy_c *player);
    static dAcPy_c *getPlayer(int plrNo);
    static void decideCtrlPlrNo(); ///< Sets the control player to the lowest active player number.

    /// @brief Registers a Yoshi with the manager.
    /// @return Whether there was a free Yoshi slot.
    static bool setYoshi(daPlBase_c *yoshi);

    static void releaseYoshi(daPlBase_c *yoshi); ///< Unregisters a Yoshi from the manager.
    static daYoshi_c *getYoshi(int plrNo); ///< Gets the Yoshi ridden by the given player.
    static int getYoshiNum(); ///< Gets the number of Yoshis.
    static daYoshi_c *getYoshiDirectP(int yoshiNo); ///< Gets the Yoshi by its slot number.

    /// @brief Gets the controlled player (either a player or a Yoshi).
    /// @param plrNo The player number.
    static daPlBase_c *getCtrlPlayer(int plrNo);

    /// @brief Gets the model type a player spawns with.
    static dPyMdlMng_c::ModelType_e getCourseInPlayerModelType(u8 plrNo);

    /// @brief Stores the color and fruit count of a player's Yoshi for the next scene.
    static void setCarryOverYoshiInfo(u8 plrNo, u8 yoshiColor, int fruitCount);

    static int getYoshiColor(u8 plrNo);
    static int getYoshiFruit(u8 plrNo);

    /// @brief Returns a bitfield of which players affect the camera scrolling.
    static u8 getActScrollInfo();

    static int getScrollNum(); ///< Gets the number of entered players that affect scrolling.

    /// @brief Marks a player as active.
    /// @return Whether the player was not already active.
    static bool addNum(int plrNo);

    /// @brief Marks a player as inactive.
    /// @return Whether the player was active.
    static bool decNum(int plrNo);

    static void addNum(); ///< Increments the active player count.
    static void decNum(); ///< Decrements the active player count.
    static int getNumInGame(); ///< Gets the number of entered players who have lives left.
    static int getEntryNum(); ///< Gets the number of entered players.
    static int getItemKinopioNum(); ///< Gets the number of Rescue Toads.
    static daPlBase_c *getItemKinopio(); ///< Gets the first Rescue Toad, if there is one.

    /// @brief Gets the number of the player playing as the given character, or @p -1 if no player uses the character.
    static int getPlayerNo(daPyLabel::Type_e type);

    /**
     * @brief Redirects a Rescue Toad's player number to player 0.
     * @details This is used to credit coins, lives and score collected by a Rescue Toad to Mario.
     * @param plrNo The player number, which is changed to @p 0 if it belongs to a Rescue Toad.
     * @return Whether the player number was changed.
     */
    static bool changeItemKinopioPlrNo(int &plrNo);

    /// @brief Gets the i-th player number in the order they should be spawned in.
    static int getCourseInListPlrNo(int i);

    static int getCoinAll(); ///< Gets the total coin count of all players.
    static void incCoin(int plrNo); ///< Gives a player a coin and handles the 1-Up that is awarded for every 100 coins.

    /**
     * @brief Gives a player extra lives.
     * @param plrNo The player number.
     * @param add The number of lives to add.
     * @param withSound Whether to play the 1-Up sound effect.
     */
    static void addRest(int plrNo, int add, bool withSound);
    static void incRestAll(bool withSound); ///< Gives every entered player an extra life.
    static int decRest(int plrNo); ///< Takes a life away from a player.

    static void addScore(int score, int plrNo); ///< Adds to the score.

    static void setCourseInStarBGM(); ///< Starts the star music if the level was entered with a star.
    static void startStarBGM(); ///< Starts the star music.
    static void stopStarBGM(); ///< Stops the star music unless a player is not nearing the end of a star power-up.

    static void startMissBGM(int plrNo); ///< Plays the player-down music (except for Rescue Toads).
    static void startYoshiBGM(); ///< Starts the Yoshi music layer.
    static void stopYoshiBGM(); ///< Stops the Yoshi music, unless a player still rides a Yoshi.

    /// @brief Toggles a BGM bitflag depending on whether only one player remains alive in multiplayer mode.
    static void checkLastAlivePlayer();

    static void executeLastPlayer(); ///< Calls daPlBase_c::executeLastPlayer on all Yoshis and players.
    static void executeLastAll(); ///< Calls daPlBase_c::executeLastAll on all Yoshis and players.

    /// @brief Deletes the off-screen riderless Yoshi farthest from the center of the screen.
    /// @return Whether a Yoshi was deleted.
    static bool deleteCullingYoshi();

    /**
     * @brief Triggers the screen shake and rumble for a player's ground pound.
     * @param quakeType The quake type.
     * @param plrNo The player number.
     */
    static void setHipAttackQuake(int quakeType, u8 plrNo);

    /// @brief Plays the combined ground pound effect for all players who recently ground-pounded.
    static void setCombiHipAttackEffect();

    static void checkBonusNoCap(); ///< Sets the no-cap flag if Mario has at least 99 lives.

    /// @brief Assigns a free draw layer to a Yoshi and brings it to the front.
    static void initYoshiPriority(daPlBase_c *yoshi);

    /// @brief Brings a Yoshi to the front, moving the Yoshis that were in front of it back.
    static void setYoshiPriority(daPlBase_c *yoshi);

    static bool isEffectStop(int plrNo); ///< Returns whether a player's effects are paused.
    static bool isAcceptQuake(int plrNo); ///< Returns whether a player is affected by quakes.
    static bool isCreateBalloon(int plrNo); ///< Returns whether a player spawns in a bubble.

    /// @brief Resets any player data carried over between scenes that is out of range.
    static void checkCorrectCreateInfo();

    static bool isSingleplayer() { return getEntryNum() == 1; }
    static bool isMultiplayer() { return getEntryNum() > 1; }

    static bool isItemKinopio(int plrNo) {
        bool res = false;
        daPlBase_c *player = getPlayer(plrNo);
        if (player != nullptr && player->isItemKinopio()) {
            res = true;
        }
        return res;
    }

    static BOOL getPlayerEntry(int plrNo) { return mPlayerEntry[plrNo]; }
    static void setPlayerEntry(int plrNo, BOOL entry) { mPlayerEntry[plrNo] = entry; }
    static daPyLabel::Type_e getPlayerType(int plrNo) { return mPlayerType[plrNo]; }
    static void setPlayerType(int plrNo, daPyLabel::Type_e plrType) { mPlayerType[plrNo] = plrType; }

    static daPyLabel::Mode_e getPlayerMode(int plrType) { return mPlayerMode[plrType]; }
    static void setPlayerMode(daPyLabel::Type_e plrType, daPyLabel::Mode_e mode) { mPlayerMode[plrType] = mode; }
    static u32 getCreateItem(daPyLabel::Type_e plrType) { return mCreateItem[plrType]; }
    static void setCreateItem(daPyLabel::Type_e plrType, u32 item) { mCreateItem[plrType] = item; }
    static int getRest(daPyLabel::Type_e plrType) { return mRest[plrType]; }
    static void setRest(daPyLabel::Type_e plrType, int rest) { mRest[plrType] = rest; }
    static int getCoin(daPyLabel::Type_e plrType) { return mCoin[plrType]; }
    static void setCoin(daPyLabel::Type_e plrType, int coin) { mCoin[plrType] = coin; }
    static void incCoin(daPyLabel::Type_e plrType) { mCoin[plrType]++; }
    static int getScore() { return mScore; }
    static void setScore(int score) { mScore = score; }

    static int getNum() { return mNum; }
    static u32 getCtrlPlrNo() { return mCtrlPlrNo; }

    static u32 plrNoFlag(u8 plrNo) { return (1 << plrNo); }

    static bool checkPlayer(int plrNo) { return mActPlayerInfo & plrNoFlag(plrNo); }
    static void setPlayer(int plrNo) { mActPlayerInfo |= plrNoFlag(plrNo); }

    static s16 getStarTime(int plrNo) { return m_star_time[plrNo]; }
    static void setStarTime(int plrNo, s16 time) { m_star_time[plrNo] = time; }
    static s16 getStarCount(int plrNo) { return m_star_count[plrNo]; }
    static void setStarCount(int plrNo, s16 count) { m_star_count[plrNo] = count; }

    static daPyLabel::Mode_e getKinopioMode() { return mKinopioMode; }
    static int getTimeUpPlayerNum() { return mTimeUpPlayerNum; }
    static void incTimeUpPlayerNum() { mTimeUpPlayerNum++; }
    static void setAllBalloon() { mAllBalloon = TRUE; }
    static void onPauseEnable(int plrNo) { mPauseEnableInfo |= (1 << plrNo); }
    static void offPauseEnable(int plrNo) { mPauseEnableInfo &= ~(1 << plrNo); }
    static void setPauseDisable() { mPauseDisable = TRUE; }
    static void onStopTimer(int plrNo) { mStopTimerInfo |= (1 << plrNo); }
    static void offStopTimer(int plrNo) { mStopTimerInfo &= ~(1 << plrNo); }
    static int getKinopioCarryCount() { return mKinopioCarryCount; }
    static void incKinopioCarryCount() { mKinopioCarryCount++; }

    static daPyDemoMng_c mDemoManager;
    static dMultiMng_c mMultiManager;
    static dAttention_c mAttention;
    static dPyEffectMng_c mEffectMng;

private:
    static fBaseID_e m_playerID[PLAYER_COUNT]; ///< The actor ID of each player.
    static fBaseID_e m_yoshiID[PLAYER_COUNT]; ///< The actor IDs of each Yoshi.

    static int mCourseInList[PLAYER_COUNT]; ///< Player numbers in course entry order.
    static int m_yoshiFruit[PLAYER_COUNT]; ///< The fruit count of each player's Yoshi.

    static BOOL mPlayerEntry[PLAYER_COUNT]; ///< Whether each player has entered the game.
    static daPyLabel::Type_e mPlayerType[PLAYER_COUNT]; ///< The character each player plays as.
    static daPyLabel::Mode_e mPlayerMode[PLAYER_COUNT]; ///< The power-up of each character.
    static u32 mCreateItem[PLAYER_COUNT]; ///< Each character's PLAYER_CREATE_ITEM_e flags.

    static int mRest[PLAYER_COUNT]; ///< The life count of each character.
    static int mCoin[PLAYER_COUNT]; ///< The coin count of each character.

    static int m_quakeTimer[PLAYER_COUNT]; ///< Frames left to join a combined ground pound.
    static u32 m_quakeEffectFlag[PLAYER_COUNT]; ///< Whether the combined ground pound effect ran.

    static int mNum; ///< The number of active players (excluding Rescue Toads).
    static u32 mCtrlPlrNo; ///< The control player number (the lowest active player number).
    static u8 mActPlayerInfo; ///< Bitfield of active player numbers.
    static u8 m_yoshiColor[PLAYER_COUNT]; ///< The color of each player's Yoshi.
    static s16 m_star_time[PLAYER_COUNT]; ///< The time remaining for each player's star power. (For carrying over to the next scene)
    static s16 m_star_count[PLAYER_COUNT]; ///< The combo count for each player's star power. (For carrying over to the next scene)
    static int mScore; ///< The shared score.
    static daPyLabel::Mode_e mKinopioMode; ///< The Rescue Toad's power-up.
    static int mTimeUpPlayerNum; ///< The number of players who ran out of time.
    static BOOL mAllBalloon; ///< Whether all players are in bubbles.

    static int mPauseEnableInfo; ///< Bitfield of player numbers that are allowed to pause the game.
    static BOOL mPauseDisable; ///< Whether pausing is disabled entirely.

    static int mStopTimerInfo; ///< Bitfield of players in a cutscene that should pause the timer.
    static int mStopTimerInfoOld; ///< The value of #mStopTimerInfo in the previous frame.

    static BOOL mQuakeTrigger; ///< Whether a screen shake was active in the previous frame.
    static u32 mBgmState; ///< BGM flags. Value is a bitfield of BgmStateFlags_e values.
    static BOOL mBonusNoCap; ///< Whether Mario should be capless.
    static int mKinopioCarryCount; ///< How often a Rescue Toad has been picked up.
};
