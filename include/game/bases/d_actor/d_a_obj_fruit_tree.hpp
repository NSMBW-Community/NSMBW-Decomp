#pragma once
#include <game/common/d_enemy/d_enemy.hpp>
#include <game/common/d_heap_allocator.hpp>

/**
 * @brief A decorative leafy bush used for Yoshi fruits.
 * @ingroup bases
 * @details The actor can be placed in layer 2.
 * @paramtable
 * @bug Bushes with sizes larger than #SIZE_SMALL spawn too late when approached from above due
 * to the bounding box not being adjusted.
 */
class daObjFruitTree_c : public dEn_c {
public:

    /// @brief The possible bush styles.
    enum STYLE_e {
        STYLE_REGULAR, ///< The regular bush style.
        STYLE_MOUNTAIN, ///< The mountain bush style, with a yellow-ish color.
    };

    /// @brief The possible bush sizes.
    enum SIZE_e {
        SIZE_SMALL,
        SIZE_MEDIUM,
        SIZE_LARGE,
        SIZE_EXTRA_LARGE,
    };

    daObjFruitTree_c() {} ///< Creates a new daObjFruitTree_c.

    virtual int create() override;
    virtual int doDelete() override;
    virtual int execute() override;
    virtual int draw() override;
    virtual ~daObjFruitTree_c() {} ///< Deletes the daObjFruitTree_c.

    dHeapAllocator_c mHeapAllocator; ///< The allocator.
    nw4r::g3d::ResFile mResFile; ///< The resource file.
    m3d::mdl_c mBushModel; ///< The bush model.
    m3d::anmChr_c mBushAnim; ///< The bush model animation.

    ACTOR_PARAM_CONFIG(Size, 0, 4); ///< The size of the bush. @see SIZE_e
    ACTOR_PARAM_CONFIG(Style, 4, 4); ///< The style of the bush. @see STYLE_e
};
