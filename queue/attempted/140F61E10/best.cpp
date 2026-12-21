typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern int g_0000000141D38140;   // 0x0000000141D38140

inline void* AllocateMemory_140F61E10(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// A reference-counted 0x78-byte pool slot.
struct Item_140F61E10
{
    char aUnk00[0x8];
    long nRefs;                             // 0x08
    char aUnk0C[0x6C];
};

// A pool of 0x100 slots; the first field links it to the next pool.
struct Pool_140F462A0
{
    Pool_140F462A0* pNext;                  // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    unsigned int nFree;                     // 0x30
    unsigned char aFree[0x100];             // 0x34
    char aUnk134[0x4];
    Item_140F61E10 aItems[0x100];           // 0x138
};
Pool_140F462A0* sub_0000000140F462A0(Pool_140F462A0* pThis);   // 0x0000000140F462A0

__forceinline unsigned int TakeFree_140F61E10(Pool_140F462A0* pPool)
{
    EnterCriticalSection(&pPool->tLock);
    --pPool->nFree;
    unsigned int nIndex = pPool->aFree[pPool->nFree];
    LeaveCriticalSection(&pPool->tLock);
    return nIndex;
}

struct ItemRef_140F61E10
{
    Item_140F61E10* pItem;
};

struct Owner_140F61E10
{
    ItemRef_140F61E10 sub_0000000140F61E10(Pool_140F462A0* pFirst);
};

// Hands out a free slot from the first pool that has one, adding a new pool after the first when all are full; the
// returned reference holds a count on the slot.
// 0x0000000140F61E10
ItemRef_140F61E10 Owner_140F61E10::sub_0000000140F61E10(Pool_140F462A0* pFirst)
{
    ItemRef_140F61E10 tRef;
    Pool_140F462A0* pPool = pFirst;
    unsigned int nIndex;
    do
    {
        if (pPool->nFree)
        {
            nIndex = TakeFree_140F61E10(pPool);
            if (nIndex != g_0000000141D38140)
                goto found;
        }
        pPool = pPool->pNext;
    } while (pPool);
    {
        void* pMemory = AllocateMemory_140F61E10(0x7938, 0x80);
        if (!pMemory)
            goto none;
        pPool = sub_0000000140F462A0((Pool_140F462A0*)pMemory);
        if (!pPool)
            goto none;
        pPool->pNext = pFirst->pNext;
        pFirst->pNext = pPool;
        if (!pPool->nFree)
            goto none;
        nIndex = TakeFree_140F61E10(pPool);
        if (nIndex == g_0000000141D38140)
            goto none;
    }
found:
    tRef.pItem = &pPool->aItems[nIndex];
    if (tRef.pItem)
        _InterlockedIncrement(&tRef.pItem->nRefs);
    return tRef;
none:
    tRef.pItem = nullptr;
    return tRef;
}
