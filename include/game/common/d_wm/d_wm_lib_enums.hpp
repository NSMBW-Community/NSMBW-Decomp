#pragma once

namespace dWmLib {

/// @unofficial
enum Direction3D_e {
    DIR3D_UP,
    DIR3D_DOWN,
    DIR3D_FRONT,
    DIR3D_BACK,
    DIR3D_LEFT,
    DIR3D_RIGHT
};

/// @unofficial
enum SttsClear_e {
    CLEAR_STATUS_NONE, ///< None of the course exits have been cleared.
    CLEAR_STATUS_ALL, ///< All the course exits have been cleared, either with or without Super Guide.
    CLEAR_STATUS_NORMAL, ///< Only the normal exit has been cleared.
    CLEAR_STATUS_SECRET, ///< Only the secret exit has been cleared.
    CLEAR_STATUS_SUPER_GUIDE ///< Only the normal exit has been cleared, only by the Super Guide.
};

/// @unofficial
enum CourseType_e {
    COURSE_TYPE_NORMAL,
    COURSE_TYPE_GHOST,
    COURSE_TYPE_TOWER,
    COURSE_TYPE_CASTLE,
    COURSE_TYPE_KINOKO,
    COURSE_TYPE_JUNCTION,
    COURSE_TYPE_CANNON,
    COURSE_TYPE_STAGE_37,
    COURSE_TYPE_KOOPA_SHIP,
    COURSE_TYPE_KINOKO_START,
    COURSE_TYPE_PEACH_CASTLE,
    COURSE_TYPE_INVALID
};

/// @unofficial
enum PlayResultStatus_e {
    PLAY_RESULT_ABANDONED, ///< The course was abandoned.
    PLAY_RESULT_UNK_FAILED, ///< The course was failed. @decompnote{Difference from regular failed still unknown.}
    PLAY_RESULT_COMPLETED_NORMAL_FIRST, ///< The course's normal exit was completed for the first time.
    PLAY_RESULT_COMPLETED_SECRET_FIRST, ///< The course's secret exit was completed for the first time.
    PLAY_RESULT_COMPLETED_NORMAL_FIRST_SUPER_GUIDE, ///< The course's normal exit was completed for the first time with the Super Guide.
    PLAY_RESULT_COMPLETED_ALREADY_CLEARED, ///< The course was already cleared with the current exit.
    PLAY_RESULT_FAILED, ///< The course was failed.
    PLAY_RESULT_COMPLETED_ALREADY_CLEARED_SUPER_GUIDE, ///< The course's normal exit was completed with the Super Guide, having previously been cleared with it.
    PLAY_RESULT_NOT_CURRENT_COURSE, ///< The course that was completed does not match the given course node.
    PLAY_RESULT_UNINITIALIZED ///< The initial value, should never appear.
};

enum TypePoint_e {
    POINT_TYPE_INTERSECTION,
    POINT_TYPE_PATH,
    POINT_TYPE_START_NODE,
    POINT_TYPE_REGULAR_COURSE,
    POINT_TYPE_OTHER
};

} // namespace dWmLib
