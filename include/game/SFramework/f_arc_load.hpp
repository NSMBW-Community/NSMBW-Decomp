#pragma once
#include <types.h>

/// @brief A helper class for loading a list of archive files.
/// @ingroup sframework
/// @unused
class fArcLoad_c {
    /// @brief The possible loading states.
    /// @unofficial
    enum Status_e {
        STATUS_UNLOADED, ///< No archive has been loaded yet.
        STATUS_LOADING, ///< An archive is still being loaded.
        STATUS_LOADED ///< The archive (list) has been loaded successfully.
    };

    s16 mStatus; ///< The current loading state. Value is a Status_e.
    s16 mCount; ///< The number of loaded archives.
    const char **mpArcList; ///< The names of the archives to load, terminated by a @p nullptr entry.
    u8 mPad[6];
    s16 mUnknown;

    virtual ~fArcLoad_c(); ///< Destroys the loader. @decompnote{Stripped out of binary.} @unofficial

    /// @brief Loads an archive, or continues loading it.
    /// @return The new loading state. Value is a Status_e.
    /// @decompnote{Stripped out of binary.} @unofficial
    virtual int loadArc(const char *arcName);

    /// @brief Unloads an archive.
    /// @decompnote{Stripped out of binary.} @unofficial
    virtual void deleteArc(const char *arcName);

public:
    /// @brief Unloads all loaded archives in reverse loading order.
    void arcListDelete();

    /// Loads the archives in the list, continuing from where the previous call stopped.
    /// @param loadAll Whether to move on to the next archive after one is loaded.
    /// @return The new loading state, or #STATUS_LOADED if there is no list. Value is a Status_e.
    int arcListLoad(BOOL loadAll);

    /// @brief Checks if the loader is ready for deletion.
    /// @details If an archive is still being loaded, this attempts to finish it without starting another one.
    /// @return Whether no archive is being loaded anymore.
    bool checkDelete();
};
