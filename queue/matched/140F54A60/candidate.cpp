// Releases the reference held by each of nCount 0x28-byte slots: the last reference destroys the object and frees
// it through the free hook (or the default free).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_140F54A60
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_140F54A60
{
    char unk0x00[8];
    char unk0x08[0x10];
    Shared_140F54A60* pShared;              // 0x18
    char unk0x20[8];
};

__forceinline void Release_140F54A60(Shared_140F54A60* pShared)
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

// 0x0000000140F54A60
void sub_0000000140F54A60(Slot_140F54A60* pSlots, void* pUnused, int nCount)
{
    (void)pUnused;
    const unsigned long long nEnd = (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        Release_140F54A60(pSlots[nEnd + i].pShared);
}
