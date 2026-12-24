extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_140ED05B0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_140ED0730
{
    char unk0x00[8];
    char unk0x08[0x10];
    Shared_140ED05B0* pShared;              // 0x18
    char unk0x20[8];
};

__forceinline void Release_140ED05B0(Shared_140ED05B0* pShared)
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

void sub_0000000140ED0730(Slot_140ED0730* pSlots, void* pUnused, int nCount);   // 0x0000000140ED0730

inline void Free_140ED05B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Owner_140ED05B0
{
    char unk0x00[8];
    Shared_140ED05B0* pShared;              // 0x08
    void* pFirst;                           // 0x10
    char unk0x18[8];
    void* pSecond;                          // 0x20
    char unk0x28[8];
    Slot_140ED0730* pSlots;                 // 0x30
    int nSlots;                             // 0x38
};

// Releases the slots and frees their block, frees the two buffers, then drops the shared object.
// 0x0000000140ED05B0
void sub_0000000140ED05B0(Owner_140ED05B0* pThis)
{
    if (pThis->pSlots)
    {
        sub_0000000140ED0730(pThis->pSlots, nullptr, pThis->nSlots);
        if (pThis->pSlots)
        {
            Free_140ED05B0(pThis->pSlots);
            pThis->pSlots = nullptr;
        }
    }
    if (pThis->pSecond)
    {
        Free_140ED05B0(pThis->pSecond);
        pThis->pSecond = nullptr;
    }
    if (pThis->pFirst)
    {
        Free_140ED05B0(pThis->pFirst);
        pThis->pFirst = nullptr;
    }
    Release_140ED05B0(pThis->pShared);
}
