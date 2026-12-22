// Takes a request for the controller's current id: when already engaged, checks that the source still reports the
// same id as the controller's own feed; when idle, engages, copies the source's state, takes the given target and
// works out whether the feed is away, then hands on; when busy with another target, asks to switch first.

#include <intrin.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Obj_14093C530;
Obj_14093C530* sub_000000014093C530(Obj_14093C530* pThis, const Obj_14093C530* pOther);   // 0x000000014093C530

struct IdSource_140937E50
{
    virtual void Slot0();
    virtual void GetId(int* pId);
};

struct Source_140937E50
{
    void* pUnk00;
    IdSource_140937E50* pIds;               // 0x08
};

struct Target_140937E50 : Shared_0000000140614050
{
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual bool CanSwitchTo(Target_140937E50* pOther);   // 0x28
};

struct TargetRef_140937E50
{
    Target_140937E50* p;
};

extern int g_0000000141EBB498;   // 0x0000000141EBB498

struct Controller_140937E50
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual bool PrepareSwitch(void* pArg, Obj_14093C530* pState, Source_140937E50* pSource);   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual bool Engage(Source_140937E50* pSource, TargetRef_140937E50* pTarget);   // 0x58

    char unk0x008[0x4A0 - 0x08];
    bool bEngaged;                          // 0x4A0
    bool bFeedAway;                         // 0x4A1
    char unk0x4A2[0x550 - 0x4A2];
    Target_140937E50* pTarget;              // 0x550
    char tState[8];                         // 0x558
    IdSource_140937E50* pFeed;              // 0x560
    char unk0x568[0x5D0 - 0x568];
    int nId;                                // 0x5D0

    bool sub_0000000140937E50(void* pArg, Source_140937E50* pSource, TargetRef_140937E50* pTarget, int nId);
};

inline void Release_140937E50(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

// 0x0000000140937E50
bool Controller_140937E50::sub_0000000140937E50(void* pArg, Source_140937E50* pSource, TargetRef_140937E50* pRef, int nRequestId)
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
    Obj_14093C530* pState = (Obj_14093C530*)tState;
    if (!pTarget)
    {
        bEngaged = true;
        sub_000000014093C530(pState, (const Obj_14093C530*)pSource);
        Target_140937E50* pNew = pRef->p;
        Target_140937E50* pOld = pTarget;
        if (pNew != pOld)
        {
            if (pNew)
            {
                _InterlockedIncrement(&pNew->nRefs);
                pOld = pTarget;
            }
            pTarget = pNew;
            Release_140937E50(pOld);
        }
        pFeed->GetId(&nRequestId);
        IdSource_140937E50* pAway = nullptr;
        if (g_0000000141EBB498 == nRequestId)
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
