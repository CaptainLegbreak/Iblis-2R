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

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

inline void* AllocateMemory_140F450B0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// A pool of 0x100 slots; the first field links it to the next pool.
struct Pool_140F46BB0
{
    Pool_140F46BB0* pNext;                  // 0x00
};
Pool_140F46BB0* sub_0000000140F46BB0(Pool_140F46BB0* pThis);   // 0x0000000140F46BB0

struct PoolList_140F450B0
{
    CRITICAL_SECTION tLock;                 // 0x00
    Pool_140F46BB0* pFirst;                 // 0x28
};

// Adds pools under the lock until the list holds at least nSlots slots; false if an allocation fails.
// 0x0000000140F450B0
bool sub_0000000140F450B0(PoolList_140F450B0* pList, unsigned int nSlots)
{
    bool bResult;
    EnterCriticalSection(&pList->tLock);
    Pool_140F46BB0** ppFirst = &pList->pFirst;
    unsigned int nHave = 0;
    for (Pool_140F46BB0* pPool = (Pool_140F46BB0*)ppFirst; pPool; pPool = pPool->pNext)
        nHave += 0x100;
    for (; nHave < nSlots; nHave += 0x100)
    {
        void* pMemory = AllocateMemory_140F450B0(0xA938, 0x80);
        Pool_140F46BB0* pPool = pMemory ? sub_0000000140F46BB0((Pool_140F46BB0*)pMemory) : nullptr;
        if (!pPool)
        {
            bResult = false;
            goto done;
        }
        pPool->pNext = *ppFirst;
        *ppFirst = pPool;
    }
    bResult = true;
done:
    LeaveCriticalSection(&pList->tLock);
    return bResult;
}
