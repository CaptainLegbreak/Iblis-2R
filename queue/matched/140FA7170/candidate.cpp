// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140FA7170
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140FA7170
{
    Shared_0000000140FA7170* pShared;
};

struct SharedRef_0000000140614050
{
    ~SharedRef_0000000140614050()
    {
        Shared_0000000140FA7170* pOld = pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Shared_0000000140FA7170* pShared;
};

struct Owner_140FA7000
{
    char _unk0x000[0x238];
    char pTarget[0x08];                           // +0x238
};

void sub_0000000140FA6AF0(Owner_140FA7000* pOwner, bool bFlag);                      // 0x0000000140FA6AF0
// iblis: differs this unit only sees the part of the type it uses
SharedRef_0000000140614050* sub_0000000140FA7240(Owner_140FA7000* pOwner, SharedRef_0000000140614050* pOut);   // 0x0000000140FA7240
// iblis: differs this unit only sees the part of the type it uses
SharedRef_0000000140614050* sub_0000000140FA80C0(SharedRef_0000000140614050* pThis, SharedRef_0000000140614050* pOther);   // 0x0000000140FA80C0
void Refresh(Owner_140FA7000* pOwner);                               // 0x0000000140FA7D20
void sub_00000001407EC940(Owner_140FA7000* pOwner);                               // 0x00000001407EC940
// iblis: differs this unit only sees the part of the type it uses

// Refreshes the owner: updates its state, stores a freshly built shared value at +0x238, then finishes the update.
// 0x0000000140FA7170
void sub_0000000140FA7170(Owner_140FA7000* pOwner)
{
    sub_0000000140FA6AF0(pOwner, true);
    {
        SharedRef_0000000140614050 tValue;
        sub_0000000140FA80C0((SharedRef_0000000140614050*)pOwner->pTarget, sub_0000000140FA7240(pOwner, &tValue));
    }
    Refresh(pOwner);
    sub_00000001407EC940(pOwner);
}
