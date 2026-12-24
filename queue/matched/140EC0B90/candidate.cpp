#include <new>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs the trailing retry argument of the verified prototype is an empty tag object, passed in no register

// Allocates through the installed hook, or the default allocator (as 0x140EED600 does).
inline void* Allocate_140EC0B90(unsigned long long nSize, unsigned long long nAlignment)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlignment, 0);
    return sub_0000000140771E50(nSize, nAlignment, 0);
}

// One block of 256 entries; its first member links the blocks.
struct Pool_140EC26B0
{
    Pool_140EC26B0* pNext;
    char aData[0x1A138 - 8];

    Pool_140EC26B0();   // 0x0000000140EC26B0
};

// A pool guarded by a critical section; its blocks hang off the link at +0x28.
struct BlockPool_140EC0B90
{
    char aSection[0x28];                // 0x00 the critical section
    Pool_140EC26B0* pBlocks;            // 0x28

    bool Reserve(unsigned int nCount);
};

// Adds blocks until the pool holds at least nCount entries; false if a block cannot be allocated.
// 0x0000000140EC0B90
bool BlockPool_140EC0B90::Reserve(unsigned int nCount)
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)aSection);
    bool bResult;
    unsigned int nCapacity = 0;
    for (Pool_140EC26B0* pBlock = (Pool_140EC26B0*)&pBlocks; pBlock; pBlock = pBlock->pNext)
        nCapacity += 0x100;
    for (;;)
    {
        if (nCapacity >= nCount)
        {
            bResult = true;
            break;
        }
        void* pMemory = Allocate_140EC0B90(sizeof(Pool_140EC26B0), 0x80);
        Pool_140EC26B0* pBlock = pMemory ? new (pMemory) Pool_140EC26B0 : nullptr;
        if (!pBlock)
        {
            bResult = false;
            break;
        }
        nCapacity += 0x100;
        pBlock->pNext = pBlocks;
        pBlocks = pBlock;
    }
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)aSection);
    return bResult;
}
