// Releases the reference held by each 0x18-byte slot in [nFirst, nLast): the last reference destroys the object and frees
// it through the free hook (or the default free).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_140796D20
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_140796D20
{
    char unk0x00[0x10];
    Shared_140796D20* pShared;              // 0x10
};

__forceinline void Release_140796D20(Shared_140796D20* pShared)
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

// 0x0000000140796D20
void sub_0000000140796D20(Slot_140796D20* pSlots, int nFirst, int nLast)
{
    const unsigned long long nEnd = (unsigned int)nLast;
    for (long long i = nFirst - nLast; i < 0; ++i)
        Release_140796D20(pSlots[nEnd + i].pShared);
}
