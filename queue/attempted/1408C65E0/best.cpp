// Takes a request for the controller's current id: when already engaged, checks that the source still reports the
// same id as the controller's own feed; when idle, engages, copies the source's state, takes the given target and
// works out whether the feed is away, then hands on; when busy with another target, asks to switch first.

#include <intrin.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Obj_1408CACC0;
Obj_1408CACC0* sub_00000001408CACC0(Obj_1408CACC0* pThis, const Obj_1408CACC0* pOther);   // 0x00000001408CACC0

struct IdSource_1408C65E0
{
    virtual void Slot0();
    virtual void GetId(int* pId);
};

struct Source_1408C65E0
{
    void* pUnk00;
    IdSource_1408C65E0* pIds;               // 0x08
};

struct Target_1408C65E0 : Shared_00000001405A5060
{
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual bool CanSwitchTo(Target_1408C65E0* pOther);   // 0x28
};

struct TargetRef_1408C65E0
{
    Target_1408C65E0* p;
};

extern int g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Controller_1408C65E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual bool PrepareSwitch(void* pArg, Obj_1408CACC0* pState, Source_1408C65E0* pSource);   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual bool Engage(Source_1408C65E0* pSource, TargetRef_1408C65E0* pTarget);   // 0x58

    char unk0x008[0x4A0 - 0x08];
    bool bEngaged;                          // 0x4A0
    bool bFeedAway;                         // 0x4A1
    char unk0x4A2[0x550 - 0x4A2];
    Target_1408C65E0* pTarget;              // 0x550
    char tState[8];                         // 0x558
    IdSource_1408C65E0* pFeed;              // 0x560
    char unk0x568[0x5D0 - 0x568];
    int nId;                                // 0x5D0

    bool sub_00000001408C65E0(void* pArg, Source_1408C65E0* pSource, TargetRef_1408C65E0* pTarget, int nId);
};

inline void Release_1408C65E0(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

// 0x00000001408C65E0
bool Controller_1408C65E0::sub_00000001408C65E0(void* pArg, Source_1408C65E0* pSource, TargetRef_1408C65E0* pRef, int nRequestId)
{
    if (nRequestId != nId)
        return false;
    if (bEngaged)
    {
        pSource->pIds->GetId(&nRequestId);
        int nFeedId;
        pFeed->GetId(&nFeedId);
        if (nFeedId != nRequestId)
            return false;
    }
    Obj_1408CACC0* pState = (Obj_1408CACC0*)tState;
    if (!pTarget)
    {
        bEngaged = true;
        sub_00000001408CACC0(pState, (const Obj_1408CACC0*)pSource);
        Target_1408C65E0* pNew = pRef->p;
        Target_1408C65E0* pOld = pTarget;
        if (pNew != pOld)
        {
            if (pNew)
            {
                _InterlockedIncrement(&pNew->nRefs);
                pOld = pTarget;
            }
            pTarget = pNew;
            Release_1408C65E0(pOld);
        }
        pFeed->GetId(&nRequestId);
        IdSource_1408C65E0* pAway = nullptr;
        if (g_0000000141DCC0C4 == nRequestId)
            pAway = pFeed;
        bFeedAway = pAway == nullptr;
    }
    else if (pTarget != pRef->p)
    {
        if (!PrepareSwitch(pArg, pState, pSource))
            return false;
        if (!pTarget->CanSwitchTo(pRef->p))
            return false;
    }
    return Engage(pSource, pRef);
}
