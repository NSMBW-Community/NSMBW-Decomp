#include <game/common/d_res.hpp>
#include <game/SMachine/m_heap.hpp>
#include <revolution/CX/CXUncompression.h>
#include <revolution/VI.h>
#include <string.h>

void (*dRes_c::mSetCallback)(const char *arcName, EGG::Heap *heap);

dRes_c::info_c::info_c() :
    mRefCount(0),
    mpDvdCmd(nullptr),
    mpArchive(nullptr),
    mpMountHeap(nullptr),
    mpArcBinary(nullptr),
    mDataHeap(nullptr),
    mpFiles(nullptr) {
}

dRes_c::info_c::~info_c() {
    if (!mpDvdCmd->mDone) {
        // Wait until the command is done
        do {
            VIWaitForRetrace();
        } while (!mpDvdCmd->mDone);
    }
    cleanup();
}

bool dRes_c::info_c::cleanup() {
    // Clean up the DVD command
    if (mpDvdCmd != nullptr) {
        if (!mpDvdCmd->mDone) {
            return false;
        }
        mpArchive = mpDvdCmd->mpArchive;
        mpArcBinary = mpDvdCmd->getArcBinary();
        mpMountHeap = mpDvdCmd->mpHeap;
        mArchiveSize = mpDvdCmd->mArchiveSize;
        mpDvdCmd->destroy();

        mpDvdCmd = nullptr;
    }

    // Clean up the archive and its associated heap
    if (mpArchive != nullptr) {
        if (mDataHeap != nullptr) {
            mHeap::destroyFrmHeap(mDataHeap);
            mDataHeap = nullptr;
        }
        mpArchive->unmount();

        mpArchive = nullptr;
        mpFiles = nullptr;
    }

    // Free the archive binary
    if (mpArcBinary != nullptr) {
        EGG::Heap::free(mpArcBinary, nullptr);

        mpArcBinary = nullptr;
    }
    return true;
}

bool dRes_c::info_c::set(const char *arcName, const char *containingFolder, u8 allocDir, EGG::Heap *heap) {
    char pathBuf[80];
    snprintf(pathBuf, sizeof(pathBuf), "/%s/%s.arc", containingFolder, arcName);
    mpDvdCmd = mDvd_mountMemArchive_c::create(pathBuf, allocDir, heap);

    if (mpDvdCmd == nullptr) {
        return false;
    }

    strncpy(mName, arcName, sizeof(mName));
    if (mSetCallback != nullptr) {
        mSetCallback(pathBuf, heap);
    }
    return true;
}

dRes_c::info_c::LOAD_STATUS_e dRes_c::info_c::setRes(callback_c *callback) {
    if (mpArchive == nullptr) {
        if (mpDvdCmd == nullptr) {
            return LOAD_ERROR;
        }
        if (!mpDvdCmd->mDone) {
            return LOAD_IN_PROGRESS;
        }

        // Copy over the properties from the DVD command, then destroy it
        mpArchive = mpDvdCmd->mpArchive;
        mpArcBinary = mpDvdCmd->getArcBinary();
        mpMountHeap = mpDvdCmd->mpHeap;
        mArchiveSize = mpDvdCmd->mArchiveSize;
        mpDvdCmd->destroy();
        mpDvdCmd = nullptr;

        if (mpArchive == nullptr) {
            return LOAD_ERROR;
        }

        // Prepare the heap for the archive data
        EGG::Heap *heap = (mpMountHeap != nullptr) ? mpMountHeap : mHeap::g_gameHeaps[mHeap::GAME_HEAP_DEFAULT];
        mDataHeap = mHeap::createFrmHeapToCurrent(-1, heap, "dRes_c::info_c::mDataHeap", 0x20, mHeap::OPT_NONE);
        if (mDataHeap == nullptr) {
            return LOAD_ERROR;
        }

        LOAD_STATUS_e resStatus = loadRes(callback);

        // Restore the previous heap
        mHeap::restoreCurrentHeap();
        mHeap::adjustFrmHeap(mDataHeap);
        if (resStatus == LOAD_ERROR) {
            return resStatus;
        }

        // Ensure data is written to main memory
        DCStoreRangeNoSync(mDataHeap, (size_t) mDataHeap->getEndAddress() - (size_t) mDataHeap);
    }

    return LOAD_SUCCESS;
}

void SearchInsideCallback_c::callback(void *file, const ARCDirEntry *dirEntry, const char *path) {
    if (dirEntry->isDir) {
        // Copy the first 4 characters of the folder name and pad with spaces
        const char *name = dirEntry->name;
        mFolderSig = '    ';
        int nameLen = strlen(name);
        memcpy(&mFolderSig, name, (nameLen <= 4) ? nameLen : 4);
    } else {
        // Callback only called for files
        u8 *cbRes = (u8 *) mpCallback->execute(file, mFolderSig, path);
        if (mFileIdx < mNumFiles) {
            mpFiles[mFileIdx++] = cbRes;
        }
    }
}

void SearchInsideCallback_c::staticCallback(void *cbInfo, void *file, const ARCDirEntry *dirEntry, const char *path) {
    ((SearchInsideCallback_c *) cbInfo)->callback(file, dirEntry, path);
}

dRes_c::info_c::LOAD_STATUS_e dRes_c::info_c::loadRes(dRes_c::callback_c *callback) {
    int numFiles = mpArchive->countFile();
    mpFiles = new u8 *[numFiles];
    if (mpFiles == nullptr) {
        return LOAD_ERROR;
    }

    // Prepare the file array
    for (u32 i = 0; i < numFiles; i++) {
        mpFiles[i] = nullptr;
    }

    if (callback != nullptr) {
        // Use the callback to populate mpFiles
        callback->init(mName);
        SearchInsideCallback_c searchCallback(callback, mpFiles, numFiles, 0, '    ');
        mpArchive->searchInside(&SearchInsideCallback_c::staticCallback, &searchCallback);
    } else {
        // Simply populate mpFiles with the files
        mpArchive->getFileArray(mpFiles, numFiles);
    }
    return LOAD_SUCCESS;
}

dRes_c::dRes_c() :
    mpArcInfos(nullptr),
    mNumArcs(0),
    mpCallback(nullptr) {
}

dRes_c::~dRes_c() {
    if (mpArcInfos != nullptr) {
        delete[] mpArcInfos;
        mpArcInfos = nullptr;
        mNumArcs = 0;
    }
}

bool dRes_c::init(u16 maxCount, callback_c *callback) {
    mpArcInfos = new info_c[maxCount];
    if (!mpArcInfos) {
        return false;
    }
    mNumArcs = maxCount;
    mpCallback = callback;

    return true;
}

bool dRes_c::setRes(const char *arcName, const char *containingFolder, u8 allocDir, EGG::Heap *heap) {
    // First try to find an existing instance of the archive
    info_c *info = getResInfo(arcName);
    if (info == nullptr) {
        // We need a new instance
        info = newResInfo();
        if (info == nullptr) {
            return false;
        }
        if (!info->set(arcName, containingFolder, allocDir, heap)) {
            info->cleanup();
            return false;
        }
    }
    info->incRefCount();
    return true;
}

bool dRes_c::deleteRes(const char *arcName) {
    info_c *info = getResInfo(arcName);
    if (info == nullptr) {
        return false;
    }

    info->decRefCount();
    if (info->getRefCount() == 0) {
        // Archive not needed anymore
        info->cleanup();
    }
    return true;
}

nw4r::g3d::ResFile dRes_c::getRes(const char *arcName, const char *resPath) const {
    void *data = nullptr;
    info_c *info = getResInfoLoaded(arcName);
    if (info != nullptr && info->getArchive() != nullptr) {
        data = info->getArchive()->getFile(resPath, nullptr);
    }
    return nw4r::g3d::ResFile(data);
}

nw4r::g3d::ResFile dRes_c::getRes(const char *arcName, const char *resPath, u32 *size) const {
    void *data = nullptr;
    int newSize = 0;
    info_c *info = getResInfoLoaded(arcName);
    if (info != nullptr && info->getArchive() != nullptr) {
        EGG::Archive *archive = info->getArchive();
        EGG::Archive::FileInfo fi;
        data = archive->getFile(resPath, &fi);
        newSize = fi.mFileSize;
    }
    *size = newSize;
    return nw4r::g3d::ResFile(data);
}

nw4r::g3d::ResFile dRes_c::getRes(const char *arcName, const char *resPath, u32 *size, int *compressionType) const {
    void *data = nullptr;
    int newSize = 0;
    info_c *info = getResInfoLoaded(arcName);
    if (info != nullptr && info->getArchive() != nullptr) {
        EGG::Archive *archive = info->getArchive();
        s32 entryID = archive->convertPathToEntryID(resPath);
        if (entryID >= 0) {
            // Resource exists
            EGG::Archive::FileInfo fi;
            data = archive->getFileFast(entryID, &fi);

            if (data != nullptr) {
                if (compressionType != nullptr) {
                    *compressionType = CX_COMPRESSION_NONE;
                }
                if (size != nullptr) {
                    *size = fi.mFileSize;
                }
            }
        } else {
            // Resource not found, try with .LZ extension
            char path[256];
            snprintf(path, sizeof(path), "%s.LZ", resPath);
            entryID = archive->convertPathToEntryID(path);

            if (entryID >= 0) {
                data = archive->getFileFast(entryID, nullptr);

                if (data != nullptr) {
                    if (compressionType != nullptr) {
                        *compressionType = ((u8 *) data)[0] & 0xF0;
                    }
                    if (size != nullptr) {
                        *size = CXGetUncompressedSize(data);
                    }
                }
            }
        }
    }
    return nw4r::g3d::ResFile(data);
}

void dRes_c::copyRes(const void *from, void *to, int size) {
    memcpy(to, from, size);
}

void dRes_c::copyRes(const void *from, void *to, int size, int compressionType) {
    if (compressionType == CX_COMPRESSION_NONE) {
        copyRes(from, to, size);
    } else {
        CXUncompressLZ(from, to);
    }
}

nw4r::g3d::ResFile dRes_c::getResSilently(const char *arcName, const char *resPath) const {
    void *data = nullptr;

    info_c *info = getResInfoLoaded(arcName);
    if (info != nullptr && info->getArchive() != nullptr) {
        EGG::Archive *archive = info->getArchive();
        s32 entryID = archive->convertPathToEntryID(resPath);

        if (entryID >= 0) {
            // Resource exists, load it
            data = archive->getFileFast(entryID, nullptr);
        }
    }

    return nw4r::g3d::ResFile(data);
}

nw4r::g3d::ResFile dRes_c::getResSilently(const char *arcName, const char *resPath, u32 *size) const {
    void *data = nullptr;
    int newSize = 0;

    info_c *info = getResInfoLoaded(arcName);
    if (info != nullptr && info->getArchive() != nullptr) {
        EGG::Archive *archive = info->getArchive();
        s32 entryID = archive->convertPathToEntryID(resPath);

        if (entryID >= 0) {
            // Resource exists, load it
            EGG::Archive::FileInfo fi;
            data = archive->getFileFast(entryID, &fi);
            newSize = fi.mFileSize;
        }
    }

    *size = newSize;

    return nw4r::g3d::ResFile(data);
}

bool dRes_c::syncAllRes() {
    info_c *info = &mpArcInfos[0];
    for (int i = 0; i < mNumArcs; i++) {
        if (info->getDvdCmd() != nullptr) {
            if (info->setRes(mpCallback) > info_c::LOAD_SUCCESS) {
                return true;
            }
        }
        info++;
    }
    return false;
}

dRes_c::info_c *dRes_c::getResInfo(const char *arcName) const {
    int count = mNumArcs; // [Needed for matching]
    info_c *info = &mpArcInfos[0];
    for (int i = 0; i < count; i++) {
        if (info->getRefCount() > 0 && strcmp(arcName, info->getName()) == 0) {
            return info;
        }
        info++;
    }
    return nullptr;
}

dRes_c::info_c *dRes_c::newResInfo() {
    info_c *info = &mpArcInfos[0];
    for (int i = 0; i < mNumArcs; i++) {
        // An info_c is free if it has no references
        if (info->getRefCount() == 0) {
            return info;
        }
        info++;
    }
    return nullptr;
}

dRes_c::info_c *dRes_c::getResInfoLoaded(const char *arcName) const {
    info_c *info = getResInfo(arcName);
    if (info == nullptr) {
        return nullptr;
    } else if (info->getArchive() == nullptr) {
        return nullptr;
    }
    return info;
}
