struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A block of 128 slots; blocks chain through pHead.
struct Pool_140F46470
{
    Pool_140F46470* pHead;                  // 0x00
    char aBody[0x38B8 - 0x08];              // 0x08
};

Pool_140F46470* sub_0000000140F46470(Pool_140F46470* pThis);   // 0x0000000140F46470

struct CriticalSection_140F44920
{
    char aData[0x28];
};

struct LockGuard_140F44920
{
    CriticalSection_140F44920* pLock;

    explicit LockGuard_140F44920(CriticalSection_140F44920* lock) : pLock(lock)
    {
        EnterCriticalSection((_RTL_CRITICAL_SECTION*)pLock);
    }
    ~LockGuard_140F44920()
    {
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)pLock);
    }
};

// A lock and an embedded first block, followed by extra blocks chained from it.
struct PoolSet_140F44920
{
    CriticalSection_140F44920 tLock;        // 0x00
    Pool_140F46470 tFirst;                  // 0x28

    bool Reserve(unsigned int nCount);
};

// Makes sure at least nCount slots exist, adding 128-slot blocks; false if a block cannot be allocated.
// 0x0000000140F44920
bool PoolSet_140F44920::Reserve(unsigned int nCount)
{
    LockGuard_140F44920 tGuard(&tLock);
    unsigned int nSlots = 0;
    for (Pool_140F46470* pPool = &tFirst; pPool; pPool = pPool->pHead)
        nSlots += 128;
    while (nSlots < nCount)
    {
        void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(sizeof(Pool_140F46470), 0x80, 0) : sub_00000001407E2F70(sizeof(Pool_140F46470), 0x80, 0);
        Pool_140F46470* pPool = pMemory ? sub_0000000140F46470((Pool_140F46470*)pMemory) : nullptr;
        if (!pPool)
            return false;
        pPool->pHead = tFirst.pHead;
        tFirst.pHead = pPool;
        nSlots += 128;
    }
    return true;
}
