#pragma once
#include <game/SFramework/f_base.hpp>
#include <game/SComponent/c_owner_set.hpp>

/// @brief The minimum required implementation for a base.
/// @ingroup bases
class dBase_c : public fBase_c, public cOwnerSetMg_c {
public:
    dBase_c(); ///< @copydoc fBase_c::fBase_c

    virtual int preCreate() override;
    virtual void postCreate(fBase_c::MAIN_STATE_e status) override;

    virtual int preDelete() override;
    virtual void postDelete(fBase_c::MAIN_STATE_e status) override;

    virtual int preExecute() override;
    virtual void postExecute(fBase_c::MAIN_STATE_e status) override;

    virtual int preDraw() override;
    virtual void postDraw(fBase_c::MAIN_STATE_e status) override;

    virtual ~dBase_c(); ///< @copydoc fBase_c::~fBase_c

    /// @brief Gets the base's kind string.
    virtual const char *getKindString() const;

    /// @copydoc fManager_c::searchBaseByProfName
    static dBase_c *searchBaseByProfName(ProfileName profile, const dBase_c *parent);

    /// @brief Sets the callbacks for the scrapped relocatable profile system.
    /// @unused
    static void initLoader();

    /// @copydoc fBase_c::createChild
    static dBase_c *createBase(ProfileName profName, dBase_c *parent, u32 param, u8 groupType);

    /// @copydoc fBase_c::createRoot
    static dBase_c *createRoot(ProfileName profName, u32 param, u8 groupType);

protected:
    const char *mpKindString; ///< The base's kind string. @unused
    const char *mpNameString; ///< The base's profile name string. @unused
};
