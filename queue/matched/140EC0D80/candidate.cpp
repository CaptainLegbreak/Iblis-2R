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

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

inline void* AllocateMemory_140EC0D80(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

// A pool of 0x100 slots; the first field links it to the next pool.
struct Pool_140EC2880
{
    Pool_140EC2880* pNext;                  // 0x00
};
Pool_140EC2880* sub_0000000140EC2880(Pool_140EC2880* pThis);   // 0x0000000140EC2880

struct PoolList_140EC0D80
{
    CRITICAL_SECTION tLock;                 // 0x00
    Pool_140EC2880* pFirst;                 // 0x28
};

// Adds pools under the lock until the list holds at least nSlots slots; false if an allocation fails.
// 0x0000000140EC0D80
bool sub_0000000140EC0D80(PoolList_140EC0D80* pList, unsigned int nSlots)
{
    bool bResult;
    EnterCriticalSection(&pList->tLock);
    Pool_140EC2880** ppFirst = &pList->pFirst;
    unsigned int nHave = 0;
    for (Pool_140EC2880* pPool = (Pool_140EC2880*)ppFirst; pPool; pPool = pPool->pNext)
        nHave += 0x100;
    for (; nHave < nSlots; nHave += 0x100)
    {
        void* pMemory = AllocateMemory_140EC0D80(0xA938, 0x80);
        Pool_140EC2880* pPool = pMemory ? sub_0000000140EC2880((Pool_140EC2880*)pMemory) : nullptr;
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
