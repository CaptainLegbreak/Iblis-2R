// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F22E40
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140F22E40
{
    Shared_0000000140F22E40* pShared;
};

struct SharedRef_00000001405A5060
{
    ~SharedRef_00000001405A5060()
    {
        Shared_0000000140F22E40* pOld = pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    Shared_0000000140F22E40* pShared;
};

struct Owner_140F22CD0
{
    char _unk0x000[0x238];
    char pTarget[0x08];                           // +0x238
};

void sub_0000000140F227C0(Owner_140F22CD0* pOwner, bool bFlag);                      // 0x0000000140F227C0
// iblis: differs this unit only sees the part of the type it uses
SharedRef_00000001405A5060* sub_0000000140F22F10(Owner_140F22CD0* pOwner, SharedRef_00000001405A5060* pOut);   // 0x0000000140F22F10
// iblis: differs this unit only sees the part of the type it uses
SharedRef_00000001405A5060* sub_0000000140F23D90(SharedRef_00000001405A5060* pThis, SharedRef_00000001405A5060* pOther);   // 0x0000000140F23D90
void Refresh(Owner_140F22CD0* pOwner);                               // 0x0000000140F239F0
void sub_000000014077B820(Owner_140F22CD0* pOwner);                               // 0x000000014077B820
// iblis: differs this unit only sees the part of the type it uses

// Refreshes the owner: updates its state, stores a freshly built shared value at +0x238, then finishes the update.
// 0x0000000140F22E40
void sub_0000000140F22E40(Owner_140F22CD0* pOwner)
{
    sub_0000000140F227C0(pOwner, true);
    {
        SharedRef_00000001405A5060 tValue;
        sub_0000000140F23D90((SharedRef_00000001405A5060*)pOwner->pTarget, sub_0000000140F22F10(pOwner, &tValue));
    }
    Refresh(pOwner);
    sub_000000014077B820(pOwner);
}
