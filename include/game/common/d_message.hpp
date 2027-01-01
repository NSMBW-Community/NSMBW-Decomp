#pragma once

#include <game/common/d_msg_res.hpp>
#include <game/common/d_dvd.hpp>

/// @brief Helper class for managing message resources.
/// @ingroup bases
class dMessage_c {
public:
    enum FillType {
        FILL_TYPE_ZERO,
        FILL_TYPE_NONE
    };

    dMessage_c(); ///< Constructs a new @p dMessage_c instance.
    ~dMessage_c(); ///< Destroys the @p dMessage_c instance.

private:
    void buildMsgRes(EGG::Heap *heap); ///< Creates a new @p MsgRes_c instance from the loaded message resource file.

public:
    static bool create(EGG::Heap *heap); ///< Loads the message resource file from disk and initializes it.
    static wchar_t *getMsg(u32 messageGroup, u32 messageID); ///< Gets a message from the group number and ID.
    static MsgRes_c *getMesRes(); ///< Gets the @p MsgRes_c instance used.

    /**
     * @brief Writes @p num into @p dst with @p digitCount decimal digits, padding it
     * to the right with zeros or spaces. At most @p writeLimit characters are
     * written, followed by a null terminator.
     *
     * @param num The number to convert.
     * @param dst The destination buffer.
     * @param writeLimit The maximum number of characters to write.
     * @param digitCount The number of digits to write.
     * @param fillType Whether to pad with zeros or spaces.
     */
    static void getStringHalfSizeNumberDigit(s32 num, wchar_t *dst, size_t writeLimit, s32 digitCount, FillType fillType);

    /// @brief Same as ::getStringHalfSizeNumberDigit, but uses full-width characters.
    static void getStringFullSizeNumberDigit(s32 num, wchar_t *dst, size_t writeLimit, s32 digitCount, FillType fillType);

    static void changetoFullSize(wchar_t *str); ///< Converts regular ASCII characters in @p str to full-width characters.

    dDvd::loader_c mLoader; ///< The loader for loading the message resource file from disk.
    void *mpFileData; ///< The raw message resource file data.
    MsgRes_c *mpMsgRes; ///< The message resource instance used to retrieve messages.
};
