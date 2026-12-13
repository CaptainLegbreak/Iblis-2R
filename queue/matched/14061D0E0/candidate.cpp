extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x000000014061D0E0
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared)
{
    Shared_0000000140614050* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}
