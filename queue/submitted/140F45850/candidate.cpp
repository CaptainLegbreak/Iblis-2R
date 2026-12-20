struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

// A block of 32 entries; blocks chain through pHead.
struct Pool_140F47190
{
    Pool_140F47190* pHead;                  // 0x00
    char aBody[0x3358 - 0x08];              // 0x08

    Pool_140F47190();   // 0x0000000140F47190
};

struct CriticalSection_140F45850
{
    char aData[0x28];
};

struct LockGuard_140F45850
{
    CriticalSection_140F45850* pLock;

    explicit LockGuard_140F45850(CriticalSection_140F45850* lock) : pLock(lock)
    {
        EnterCriticalSection((_RTL_CRITICAL_SECTION*)pLock);
    }
    ~LockGuard_140F45850()
    {
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)pLock);
    }
};

// A lock and an embedded first block, followed by extra blocks chained from it.
struct PoolSet_140F45850
{
    CriticalSection_140F45850 tLock;        // 0x00
    Pool_140F47190 tFirst;                  // 0x28

    bool Reserve(unsigned int nCount);
};

// Makes sure at least nCount slots exist, adding 32-slot blocks; false if a block cannot be allocated.
// 0x0000000140F45850
bool PoolSet_140F45850::Reserve(unsigned int nCount)
{
    LockGuard_140F45850 tGuard(&tLock);
    unsigned int nSlots = 0;
    for (Pool_140F47190* pPool = &tFirst; pPool; pPool = pPool->pHead)
        nSlots += 32;
    while (nSlots < nCount)
    {
        void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(sizeof(Pool_140F47190), 0x80, 0) : sub_00000001407E2F70(sizeof(Pool_140F47190), 0x80, 0);
        Pool_140F47190* pPool = pMemory ? new (pMemory) Pool_140F47190 : nullptr;
        if (!pPool)
            return false;
        pPool->pHead = tFirst.pHead;
        tFirst.pHead = pPool;
        nSlots += 32;
    }
    return true;
}
