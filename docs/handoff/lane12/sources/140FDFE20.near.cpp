#include <atomic>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417BA0B0[];   // 0x00000001417BA0B0

// A reference-counted object (only its counts are touched here).
struct Shared_140FDFE20
{
    const void* pVtbl;                      // 0x00
    std::atomic<int> nUses;                    // 0x08
};

// A reference-counted block that points at itself and holds an owner, a shared object and two ints, and room for two more pointers.
struct Block_140FDFE20
{
    const void* pVtbl;             // 0x00
    std::atomic<int> nUses;                    // 0x08
    std::atomic<int> nWeaks;                   // 0x0C
    Block_140FDFE20* pSelf;                 // 0x10
    void* pOwner;                           // 0x18
    Shared_140FDFE20* pShared;              // 0x20
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* pExtra;                           // 0x30
    void* pLast;                            // 0x38
};

struct Ref_140FDFE20
{
    Block_140FDFE20* pBlock;
};

static inline Block_140FDFE20* Construct_140FDFE20(Block_140FDFE20* pBlock, void* pOwner, Shared_140FDFE20* pShared, int nFirst, int nSecond)
{
    pBlock->nUses.store(0, std::memory_order_relaxed);
    pBlock->nWeaks.store(0, std::memory_order_relaxed);
    pBlock->pVtbl = g_00000001417BC638;
    pBlock->pSelf = pBlock;
    pBlock->pOwner = pOwner;
    pBlock->pShared = pShared;
    if (pShared)
        ++pShared->nUses;
    pBlock->nFirst = nFirst;
    pBlock->nSecond = nSecond;
    pBlock->pVtbl = g_00000001417BA0B0;
    pBlock->pExtra = 0;
    pBlock->pLast = 0;
    return pBlock;
}

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140FDFE20
{
    int nFirst;
    First_140FDFE20(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140FDFE20
Ref_140FDFE20* sub_0000000140FDFE20(Ref_140FDFE20* pResult, void* pOwner, Shared_140FDFE20* pShared, First_140FDFE20 tFirst, int nSecond)
{
    Block_140FDFE20* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_140FDFE20*)g_0000000141DE7268(0x40, 8, 0);
    else
        pBlock = (Block_140FDFE20*)sub_00000001407E2F70(0x40, 8, 0);
    pBlock = pBlock ? Construct_140FDFE20(pBlock, pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        ++pBlock->nUses;
    return pResult;
}
