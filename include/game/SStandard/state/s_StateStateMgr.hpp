#pragma once
#include <game/SStandard/state/s_StateMgr.hpp>

class sStateStateMgrIf_c : public sStateMgrIf_c {
public:
    virtual void changeToSubState(const sStateIDIf_c &newState) = 0;
    virtual void returnState() = 0;
    virtual bool isSubState() const = 0;
    virtual const sStateIDIf_c *getMainStateID() const = 0;
};

template <class T, template <class, class> class Manager, class Method1, class Method2>
class sStateStateMgr_c : public sStateStateMgrIf_c {
public:
    sStateStateMgr_c(T &owner, const sStateIDIf_c &initialState) :
        mainMgr(owner, initialState),
        subMgr(owner, initialState),
        currentMgr(&mainMgr) {}

    virtual void initializeState() override { currentMgr->initializeState(); }
    virtual void executeState() override { currentMgr->executeState(); }
    virtual void finalizeState() override {
        if (isSubState()) {
            returnState();
        } else {
            currentMgr->finalizeState();
        }
    }

    virtual bool isSubState() const override { return currentMgr == &subMgr; }

    virtual void returnState() override {
        if (isSubState()) {
            currentMgr->finalizeState();
            currentMgr = &mainMgr;
        }
    }

    virtual const sStateIDIf_c *getOldStateID() const override { return currentMgr->getOldStateID(); }

    virtual void refreshState() override { currentMgr->refreshState(); }

    virtual void changeToSubState(const sStateIDIf_c &newState) override {
        currentMgr = &subMgr;
        currentMgr->changeState(newState);
    }

    virtual void changeState(const sStateIDIf_c &newState) override { currentMgr->changeState(newState); }
    virtual sStateIf_c *getState() const override { return currentMgr->getState(); }
    virtual const sStateIDIf_c *getNewStateID() const override { return currentMgr->getNewStateID(); }
    virtual const sStateIDIf_c *getStateID() const override { return currentMgr->getStateID(); }
    virtual const sStateIDIf_c *getMainStateID() const override { return mainMgr.getStateID(); }

    Manager<T, Method1> mainMgr;
    Manager<T, Method2> subMgr;
    sStateMgrIf_c *currentMgr;
};
