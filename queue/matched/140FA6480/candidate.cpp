#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140FA6480
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140FA6480
{
    Shared_0000000140FA6480* pShared;
};

struct RefHolder_140FA6480
{
    ~RefHolder_140FA6480()
    {
        Shared_0000000140FA6480* pOld = pShared;
        if (pOld && ((*(std::atomic<int>*)(&pOld->nRefs))--) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Shared_0000000140FA6480* pShared;
};

struct Source_140FA6480
{
    virtual void Load(void* pState);
};

struct Owner_140FA7000_140FA6480
{
    char _unk0x000[0x140];
    Source_140FA6480 tSource; // +0x140
    char _unk0x148[0x158 - 0x148];
    char tState[0x216 - 0x158]; // +0x158
    bool bUpdating;             // +0x216
    char _unk0x217[0x238 - 0x217];
    char pTarget[0x08]; // +0x238
};

struct Transform_14104E780
{
    bool SetAngles();   // 0x000000014104E780
};
RefHolder_140FA6480* sub_0000000140FA7240(Owner_140FA7000_140FA6480* pOwner, RefHolder_140FA6480* pOut); // 0x0000000140FA7240
// iblis: differs this unit only sees the part of the type it uses
struct SharedRef_0000000140614050;
SharedRef_0000000140614050* sub_0000000140FA80C0(SharedRef_0000000140614050* pThis, SharedRef_0000000140614050* pOther);   // 0x0000000140FA80C0
void sub_0000000140FA7D20(Owner_140FA7000_140FA6480* pOwner);                    // 0x0000000140FA7D20
// iblis: differs this unit only sees the part of the type it uses

struct Updating_140FA6480
{
    Owner_140FA7000_140FA6480* pOwner;

    __forceinline Updating_140FA6480(Owner_140FA7000_140FA6480* p)
        : pOwner(p)
    {
        pOwner->bUpdating = true;
    }
    __forceinline ~Updating_140FA6480()
    {
        pOwner->bUpdating = false;
    }
};

// Refreshes the owner: loads its state from the source at +0x140 with the updating flag set, stores a freshly built shared value at +0x238, then finishes the update.
// 0x0000000140FA6480
void sub_0000000140FA6480(Owner_140FA7000_140FA6480* pOwner)
{
    pOwner->bUpdating = true;
    Source_140FA6480* pSource = &pOwner->tSource;
    pSource->Load(pOwner->tState);
    {
        Updating_140FA6480 tUpdating(pOwner);
        ((Transform_14104E780*)(&pOwner->tSource))->SetAngles();
    }
    {
        RefHolder_140FA6480 tValue;
        sub_0000000140FA80C0((SharedRef_0000000140614050*)pOwner->pTarget, (SharedRef_0000000140614050*)(sub_0000000140FA7240(pOwner, &tValue)));
    }
    sub_0000000140FA7D20(pOwner);
}
