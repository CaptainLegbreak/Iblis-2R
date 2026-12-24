#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F22150
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140F22150
{
    Shared_0000000140F22150* pShared;
};

struct RefHolder_140F22150
{
    ~RefHolder_140F22150()
    {
        Shared_0000000140F22150* pOld = pShared;
        if (pOld && ((*(std::atomic<int>*)(&pOld->nRefs))--) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    Shared_0000000140F22150* pShared;
};

struct Source_140F22150
{
    virtual void Load(void* pState);
};

struct Owner_140F22CD0_140F22150
{
    char _unk0x000[0x140];
    Source_140F22150 tSource; // +0x140
    char _unk0x148[0x158 - 0x148];
    char tState[0x216 - 0x158]; // +0x158
    bool bUpdating;             // +0x216
    char _unk0x217[0x238 - 0x217];
    char pTarget[0x08]; // +0x238
};

struct Transform_140FCA4B0
{
    bool SetAngles();   // 0x0000000140FCA4B0
};
RefHolder_140F22150* sub_0000000140F22F10(Owner_140F22CD0_140F22150* pOwner, RefHolder_140F22150* pOut); // 0x0000000140F22F10
// iblis: differs this unit only sees the part of the type it uses
struct SharedRef_00000001405A5060;
SharedRef_00000001405A5060* sub_0000000140F23D90(SharedRef_00000001405A5060* pThis, SharedRef_00000001405A5060* pOther);   // 0x0000000140F23D90
void sub_0000000140F239F0(Owner_140F22CD0_140F22150* pOwner);                    // 0x0000000140F239F0
// iblis: differs this unit only sees the part of the type it uses

struct Updating_140F22150
{
    Owner_140F22CD0_140F22150* pOwner;

    __forceinline Updating_140F22150(Owner_140F22CD0_140F22150* p)
        : pOwner(p)
    {
        pOwner->bUpdating = true;
    }
    __forceinline ~Updating_140F22150()
    {
        pOwner->bUpdating = false;
    }
};

// Refreshes the owner: loads its state from the source at +0x140 with the updating flag set, stores a freshly built shared value at +0x238, then finishes the update.
// 0x0000000140F22150
void sub_0000000140F22150(Owner_140F22CD0_140F22150* pOwner)
{
    pOwner->bUpdating = true;
    Source_140F22150* pSource = &pOwner->tSource;
    pSource->Load(pOwner->tState);
    {
        Updating_140F22150 tUpdating(pOwner);
        ((Transform_140FCA4B0*)(&pOwner->tSource))->SetAngles();
    }
    {
        RefHolder_140F22150 tValue;
        sub_0000000140F23D90((SharedRef_00000001405A5060*)pOwner->pTarget, (SharedRef_00000001405A5060*)(sub_0000000140F22F10(pOwner, &tValue)));
    }
    sub_0000000140F239F0(pOwner);
}
