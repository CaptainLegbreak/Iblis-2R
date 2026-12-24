#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CCA48[];   // 0x00000001416CCA48

// A reference-counted object (only its counts are touched here).
struct Shared_140F5BB50
{
    const void* pVtbl;                      // 0x00
    std::atomic<int> nUses;                    // 0x08
};

// A reference-counted block that points at itself and holds an owner, a shared object and two ints, and room for two more pointers.
struct Block_140F5BB50
{
    const void* pVtbl;             // 0x00
    std::atomic<int> nUses;                    // 0x08
    std::atomic<int> nWeaks;                   // 0x0C
    Block_140F5BB50* pSelf;                 // 0x10
    void* pOwner;                           // 0x18
    Shared_140F5BB50* pShared;              // 0x20
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* pExtra;                           // 0x30
    void* pLast;                            // 0x38
};

struct Ref_140F5BB50
{
    Block_140F5BB50* pBlock;
};

static inline Block_140F5BB50* Construct_140F5BB50(Block_140F5BB50* pBlock, void* pOwner, Shared_140F5BB50* pShared, int nFirst, int nSecond)
{
    pBlock->nUses.store(0, std::memory_order_relaxed);
    pBlock->nWeaks.store(0, std::memory_order_relaxed);
    pBlock->pVtbl = g_00000001416CF058;
    pBlock->pSelf = pBlock;
    pBlock->pOwner = pOwner;
    pBlock->pShared = pShared;
    if (pShared)
        ++pShared->nUses;
    pBlock->nFirst = nFirst;
    pBlock->nSecond = nSecond;
    pBlock->pVtbl = g_00000001416CCA48;
    pBlock->pExtra = 0;
    pBlock->pLast = 0;
    return pBlock;
}

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140F5BB50
{
    int nFirst;
    First_140F5BB50(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140F5BB50
Ref_140F5BB50* sub_0000000140F5BB50(Ref_140F5BB50* pResult, void* pOwner, Shared_140F5BB50* pShared, First_140F5BB50 tFirst, int nSecond)
{
    Block_140F5BB50* pBlock;
    if (g_0000000141CF8060)
        pBlock = (Block_140F5BB50*)g_0000000141CF8060(0x40, 8, 0);
    else
        pBlock = (Block_140F5BB50*)sub_0000000140771E50(0x40, 8, 0);
    pBlock = pBlock ? Construct_140F5BB50(pBlock, pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        ++pBlock->nUses;
    return pResult;
}
