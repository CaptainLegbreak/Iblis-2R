// Releases the reference held by each of nCount 0x18-byte slots: the last reference destroys the object and frees
// it through the free hook (or the default free).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_140772790
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_140772790
{
    Shared_140772790* pShared;              // 0x00
    char unk0x08[0x10];
};

__forceinline void Release_140772790(Shared_140772790* pShared)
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

// 0x0000000140772790
void sub_0000000140772790(Slot_140772790* pSlots, void* pUnused, int nCount)
{
    (void)pUnused;
    const unsigned long long nEnd = (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        Release_140772790(pSlots[nEnd + i].pShared);
}
