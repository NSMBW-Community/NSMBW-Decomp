#pragma once
#include <types.h>
/// @file

/// @brief A weak pointer node. See cWeakPtrSet_c.
/// @ingroup clib
/// @unofficial
class cWeakPtr_c {
public:
    cWeakPtr_c() : mpPtr(nullptr), mpNext(nullptr) {}

    void *mpPtr; ///< The pointer to the object being referenced.
    cWeakPtr_c* mpNext; ///< The next weak pointer for the referenced object.
};

/// @brief A set container for weak references. See cWeakPtr_c.
/// @details The set is implemented as a singly-linked list.
/// @ingroup clib
/// @unofficial
class cWeakPtrSet_c {
public:
    /// @brief Constructs a new set container.
    cWeakPtrSet_c() : mpRoot(nullptr) {}

    cWeakPtr_c* mpRoot; ///< The first element of the set.
};

namespace cWeak {

/**
* @brief Adds a weak pointer to the set.
*
* @param ptr The weak pointer to add.
* @param owner The owner of the node.
*/
void add(cWeakPtrSet_c *set, cWeakPtr_c *ptr, void *owner);

/**
* @brief Removes a node from the set.
*
* @param ptr The node to remove.
* @param owner The owner of the node.
*/
void remove(cWeakPtrSet_c *set, cWeakPtr_c *ptr, void *owner);

/// @brief Clears out the set and unlinks all child nodes.
void clear(cWeakPtrSet_c *ptr);

} // namespace cWeak

/// @brief Templated version of cWeakPtr_c.
template <typename T>
class TWeakPtr_c : public cWeakPtr_c {
public:
    TWeakPtr_c() : cWeakPtr_c() {}

    ~TWeakPtr_c() {
        T *ptr = (T *) mpPtr;
        if (ptr != nullptr) {
            ptr->removeWeakPtr(this);
        }
    }

    T *get() const { return (T *) mpPtr; }

    TWeakPtr_c &operator=(T *owner) {
        T *old = (T *) mpPtr;
        if (owner != old) {
            if (old != nullptr) {
                old->removeWeakPtr(this);
            }
            if (owner != nullptr) {
                owner->addWeakPtr(this);
            }
        }
        return *this;
    }

private:
    TWeakPtr_c(const TWeakPtr_c &) {} // = delete; (not supported in MWCC)
    TWeakPtr_c &operator=(const TWeakPtr_c &) {} // = delete; (not supported in MWCC)
};

/// @brief Templated version of cWeakPtrSet_c.
template <typename T>
class TWeakReferenceable_c {
public:
    /// @brief Destroys the set.
    ~TWeakReferenceable_c() { cWeak::clear(&mWeakPtrSet); }

    void addWeakPtr(cWeakPtr_c *node) {
        cWeak::add(&mWeakPtrSet, node, (T *) this);
    }

    void removeWeakPtr(cWeakPtr_c *node) {
        cWeak::remove(&mWeakPtrSet, node, (T *) this);
    }

private:
    cWeakPtrSet_c mWeakPtrSet;
};

/// @decompnote{Looks like a badly stripped assert.}
/// @ingroup clib
/// @unofficial
void UNK_80161880();
