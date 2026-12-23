extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_140F548E0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_140F54A60
{
    char unk0x00[8];
    char unk0x08[0x10];
    Shared_140F548E0* pShared;              // 0x18
    char unk0x20[8];
};

__forceinline void Release_140F548E0(Shared_140F548E0* pShared)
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

void sub_0000000140F54A60(Slot_140F54A60* pSlots, void* pUnused, int nCount);   // 0x0000000140F54A60

inline void Free_140F548E0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Owner_140F548E0
{
    char unk0x00[8];
    Shared_140F548E0* pShared;              // 0x08
    void* pFirst;                           // 0x10
    char unk0x18[8];
    void* pSecond;                          // 0x20
    char unk0x28[8];
    Slot_140F54A60* pSlots;                 // 0x30
    int nSlots;                             // 0x38
};

// Releases the slots and frees their block, frees the two buffers, then drops the shared object.
// 0x0000000140F548E0
void sub_0000000140F548E0(Owner_140F548E0* pThis)
{
    if (pThis->pSlots)
    {
        sub_0000000140F54A60(pThis->pSlots, nullptr, pThis->nSlots);
        if (pThis->pSlots)
        {
            Free_140F548E0(pThis->pSlots);
            pThis->pSlots = nullptr;
        }
    }
    if (pThis->pSecond)
    {
        Free_140F548E0(pThis->pSecond);
        pThis->pSecond = nullptr;
    }
    if (pThis->pFirst)
    {
        Free_140F548E0(pThis->pFirst);
        pThis->pFirst = nullptr;
    }
    Release_140F548E0(pThis->pShared);
}
