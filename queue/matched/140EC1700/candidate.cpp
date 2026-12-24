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

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs callers leave the fourth (retry tag) argument unset, so it is left out here

// A 0x4C0-byte pool block; free blocks are chained through their first field.
struct Pool_140EC3020
{
    Pool_140EC3020* pNext;
};
Pool_140EC3020* sub_0000000140EC3020(Pool_140EC3020* pThis);   // 0x0000000140EC3020

struct PoolSet_140EC1700
{
    CRITICAL_SECTION tLock;                 // 0x00
    Pool_140EC3020* pFree;                  // 0x28
};

// Under the lock, adds new blocks to the free chain until it accounts for at least nWanted (8 per link);
// false when a block cannot be made.
// 0x0000000140EC1700
bool sub_0000000140EC1700(PoolSet_140EC1700* pThis, unsigned int nWanted)
{
    EnterCriticalSection(&pThis->tLock);
    bool bResult;
    unsigned int nHave = 0;
    for (Pool_140EC3020* p = (Pool_140EC3020*)&pThis->pFree; p; p = p->pNext)
        nHave += 8;
    for (; nHave < nWanted; nHave += 8)
    {
        void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x4C0, 0x80, 0) : sub_0000000140771E50(0x4C0, 0x80, 0);
        if (!pMemory)
        {
            bResult = false;
            goto done;
        }
        Pool_140EC3020* pPool = sub_0000000140EC3020((Pool_140EC3020*)pMemory);
        if (!pPool)
        {
            bResult = false;
            goto done;
        }
        pPool->pNext = pThis->pFree;
        pThis->pFree = pPool;
    }
    bResult = true;
done:
    LeaveCriticalSection(&pThis->tLock);
    return bResult;
}
