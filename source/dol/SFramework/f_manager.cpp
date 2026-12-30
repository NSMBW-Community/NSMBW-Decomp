#include <game/SFramework/f_manager.hpp>
#include <game/SFramework/f_base.hpp>

fTrMgBaFu_c fManager_c::m_connectManage(&fBase_c::connectProc);
fLiMgBaFuPr_c fManager_c::m_createManage(&fBase_c::createPack);
fLiMgBaFuPr_c fManager_c::m_executeManage(&fBase_c::executePack);
fLiMgBaFuPr_c fManager_c::m_drawManage(&fBase_c::drawPack);
fLiMgBaFuPr_c fManager_c::m_deleteManage(&fBase_c::deletePack);
fLiMgBa_c fManager_c::m_searchManage[8];

u32 fManager_c::m_StopProcInf;
fManager_c::LOOP_PROC_e fManager_c::m_nowLoopProc = CONNECT;

int fManager_c::getSearchTableNum() {
    return ((fBase_c *) (mSearchNode.mpOwner))->mUniqueID & 7;
}

fBase_c *fManager_c::searchBaseByID(fBaseID_e id) {
    const fLiNdBaLink_c *res = m_searchManage[id & 7].searchNodeByID(id);
    if (res != nullptr) {
        return res->mpOwner;
    }
    return nullptr;
}

fBase_c *fManager_c::searchBaseByProfName(ProfileName profName, const fBase_c *parent) {
    const fTrNdBa_c *connectNode;
    if (parent != nullptr) {
        connectNode = &parent->mMng.mConnectNode;
    } else {
        connectNode = nullptr;
    }

    const fTrNdBa_c *res = m_connectManage.searchNodeByProfName(profName, connectNode);
    if (res != nullptr) {
        return res->mpOwner;
    }
    return nullptr;
}

fBase_c *fManager_c::searchBaseByGroupType(u8 groupType, const fBase_c *parent) {
    const fTrNdBa_c *connectNode;
    if (parent != nullptr) {
        connectNode = &parent->mMng.mConnectNode;
    } else {
        connectNode = nullptr;
    }

    const fTrNdBa_c *res = m_connectManage.searchNodeByGroupType(groupType, connectNode);
    if (res != nullptr) {
        return res->mpOwner;
    }
    return nullptr;
}

void fManager_c::mainLoop() {
    if ((m_StopProcInf & PROC_FLAG_DELETE) == 0) {
        m_nowLoopProc = DELETE;
        m_deleteManage.lineListProc();
    }

    if ((m_StopProcInf & PROC_FLAG_CREATE) == 0) {
        m_nowLoopProc = CREATE;
        m_createManage.lineListProc();
    }

    if ((m_StopProcInf & PROC_FLAG_EXECUTE) == 0) {
        m_nowLoopProc = EXECUTE;
        m_executeManage.lineListProc();
    }

    if ((m_StopProcInf & PROC_FLAG_DRAW) == 0) {
        m_nowLoopProc = DRAW;
        m_drawManage.lineListProc();
    }

    if ((m_StopProcInf & PROC_FLAG_CONNECT) == 0) {
        m_nowLoopProc = CONNECT;
        m_connectManage.treeListProc();
    }

    m_nowLoopProc = NONE;
}
