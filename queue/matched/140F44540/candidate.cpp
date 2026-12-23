#include <new>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs the trailing retry argument of the verified prototype is an empty tag object, passed in no register

// Allocates through the installed hook, or the default allocator (as 0x140F71930 does).
inline void* Allocate_140F44540(unsigned long long nSize, unsigned long long nAlignment)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlignment, 0);
    return sub_00000001407E2F70(nSize, nAlignment, 0);
}

// One block of 256 entries; its first member links the blocks.
struct Pool_140F460D0
{
    Pool_140F460D0* pNext;
    char aData[0xA138 - 8];

    Pool_140F460D0();   // 0x0000000140F460D0
};

// A pool guarded by a critical section; its blocks hang off the link at +0x28.
struct BlockPool_140F44540
{
    char aSection[0x28];                // 0x00 the critical section
    Pool_140F460D0* pBlocks;            // 0x28

    bool Reserve(unsigned int nCount);
};

// Adds blocks until the pool holds at least nCount entries; false if a block cannot be allocated.
// 0x0000000140F44540
bool BlockPool_140F44540::Reserve(unsigned int nCount)
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)aSection);
    bool bResult;
    unsigned int nCapacity = 0;
    for (Pool_140F460D0* pBlock = (Pool_140F460D0*)&pBlocks; pBlock; pBlock = pBlock->pNext)
        nCapacity += 0x100;
    for (;;)
    {
        if (nCapacity >= nCount)
        {
            bResult = true;
            break;
        }
        void* pMemory = Allocate_140F44540(sizeof(Pool_140F460D0), 0x80);
        Pool_140F460D0* pBlock = pMemory ? new (pMemory) Pool_140F460D0 : nullptr;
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
