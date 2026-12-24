struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A block of 128 slots; blocks chain through pHead.
struct Pool_140EC1A00
{
    Pool_140EC1A00* pHead;                  // 0x00
    char aBody[0x48B8 - 0x08];              // 0x08
};

Pool_140EC1A00* sub_0000000140EC1A00(Pool_140EC1A00* pThis);   // 0x0000000140EC1A00

struct CriticalSection_140EBFE40
{
    char aData[0x28];
};

struct LockGuard_140EBFE40
{
    CriticalSection_140EBFE40* pLock;

    explicit LockGuard_140EBFE40(CriticalSection_140EBFE40* lock) : pLock(lock)
    {
        EnterCriticalSection((_RTL_CRITICAL_SECTION*)pLock);
    }
    ~LockGuard_140EBFE40()
    {
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)pLock);
    }
};

// A lock and an embedded first block, followed by extra blocks chained from it.
struct PoolSet_140EBFE40
{
    CriticalSection_140EBFE40 tLock;        // 0x00
    Pool_140EC1A00 tFirst;                  // 0x28

    bool Reserve(unsigned int nCount);
};

// Makes sure at least nCount slots exist, adding 128-slot blocks; false if a block cannot be allocated.
// 0x0000000140EBFE40
bool PoolSet_140EBFE40::Reserve(unsigned int nCount)
{
    LockGuard_140EBFE40 tGuard(&tLock);
    unsigned int nSlots = 0;
    for (Pool_140EC1A00* pPool = &tFirst; pPool; pPool = pPool->pHead)
        nSlots += 128;
    while (nSlots < nCount)
    {
        void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(sizeof(Pool_140EC1A00), 0x80, 0) : sub_0000000140771E50(sizeof(Pool_140EC1A00), 0x80, 0);
        Pool_140EC1A00* pPool = pMemory ? sub_0000000140EC1A00((Pool_140EC1A00*)pMemory) : nullptr;
        if (!pPool)
            return false;
        pPool->pHead = tFirst.pHead;
        tFirst.pHead = pPool;
        nSlots += 128;
    }
    return true;
}
