// Releases the reference held by each 0x18-byte one of the nLast slots: the last reference destroys the object and frees
// it through the free hook (or the default free).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_14104EA30
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_14104EA30
{
    char unk0x00[0x10];
    Shared_14104EA30* pShared;              // 0x10
};

__forceinline void Release_14104EA30(Shared_14104EA30* pShared)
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

// 0x000000014104EA30
void sub_000000014104EA30(Slot_14104EA30* pSlots, int nUnused, int nLast)
{
    const unsigned long long nEnd = (unsigned int)nLast;
    for (long long i = -nLast; i < 0; ++i)
        Release_14104EA30(pSlots[nEnd + i].pShared);
}
