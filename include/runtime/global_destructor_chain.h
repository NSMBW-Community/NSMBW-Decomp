#pragma once

typedef void (*dtorPtr)(void *, int);

/// @brief Global destruction chain entry.
/// @ingroup stdlib
/// @details If @ref objectRef::mpObject "mpObject" is @p nullptr , the entry is a marker.
typedef struct objectRef {
    struct objectRef *mpLastObject; ///< A pointer to the previously generated objectRef.
    dtorPtr mpDtor; ///< A pointer to the object's default destructor.
    void *mpObject; ///< A pointer to the object.
} objectRef;
