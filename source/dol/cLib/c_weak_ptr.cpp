#include <game/cLib/c_weak_ptr.hpp>

void UNK_80161880() {}

void cWeak::add(cWeakPtrSet_c *set, cWeakPtr_c *ptr, void *owner) {
    if (set == nullptr || ptr == nullptr || owner == nullptr) {
        UNK_80161880();
    }

    if (ptr != nullptr) {
        // If the set is empty, set it as the root node
        if (set->mpRoot == nullptr) {
            set->mpRoot = ptr;

        // Else check if it's in the set
        } else {
            cWeakPtr_c *curr = set->mpRoot;
            while (curr->mpNext != nullptr) {
                if (curr->mpNext == ptr) {
                    return;
                }
                curr = curr->mpNext;
            }

            // If it isn't, add it
            curr->mpNext = ptr;
        }

        ptr->mpPtr = owner;
        ptr->mpNext = nullptr;
    }
}

void cWeak::remove(cWeakPtrSet_c *set, cWeakPtr_c *ptr, void *owner) {
    if (set == nullptr || ptr == nullptr || owner == nullptr) {
        UNK_80161880();
    }

    // Check that the owner matches
    if (ptr != nullptr && ptr->mpPtr == owner) {

        // If it's the root node, set the next node as the root
        if (set->mpRoot == ptr) {
            set->mpRoot = ptr->mpNext;

        // Else check if it's in the set
        } else {
            cWeakPtr_c *curr = set->mpRoot;
            while (curr->mpNext != ptr) {
                if (!curr->mpNext)
                    return;
                curr = curr->mpNext;
            }

            // If it is, remove it
            curr->mpNext = ptr->mpNext;
        }

        ptr->mpPtr = nullptr;
        ptr->mpNext = nullptr;
    }
}

void cWeak::clear(cWeakPtrSet_c *ptr) {
    if (ptr == nullptr) {
        UNK_80161880();
    }

    cWeakPtr_c *curr = ptr->mpRoot;
    ptr->mpRoot = nullptr;
    while (curr != nullptr) {
        cWeakPtr_c *next = curr->mpNext;
        curr->mpPtr = nullptr;
        curr->mpNext = nullptr;
        curr = next;
    }
}
