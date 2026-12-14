// Releases the reference held by each 0x10-byte slot in [nFirst, nLast): the last reference destroys the object and frees
// it through the free hook (or the default free).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_1407EE620
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_1407EE620
{
    Shared_1407EE620* pShared;              // 0x00
    char unk0x08[8];
};

__forceinline void Release_1407EE620(Shared_1407EE620* pShared)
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

// 0x00000001407EE620
void sub_00000001407EE620(Slot_1407EE620* pSlots, int nFirst, int nLast)
{
    const unsigned long long nEnd = (unsigned int)nLast;
    for (long long i = nFirst - nLast; i < 0; ++i)
        Release_1407EE620(pSlots[i + nEnd].pShared);
}
