extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CC918[];   // 0x00000001416CC918

// A reference-counted object (only its counts are touched here).
struct Shared_140F53E40
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
};

// A reference-counted block that points at itself and holds an owner, a shared object and two ints.
struct Block_140F53E40
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Block_140F53E40* pSelf;                 // 0x10
    void* pOwner;                           // 0x18
    Shared_140F53E40* pShared;              // 0x20
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* pExtra;                           // 0x30
};

struct Ref_140F53E40
{
    Block_140F53E40* pBlock;
};

static inline Block_140F53E40* Construct_140F53E40(Block_140F53E40* pBlock, void* pOwner, Shared_140F53E40* pShared, int nFirst, int nSecond)
{
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_00000001416CF058;
    pBlock->pSelf = pBlock;
    pBlock->pOwner = pOwner;
    pBlock->pShared = pShared;
    if (pShared)
        _InterlockedIncrement(&pShared->nUses);
    pBlock->nSecond = nSecond;
    pBlock->nFirst = nFirst;
    pBlock->pVtbl = g_00000001416CC918;
    pBlock->pExtra = 0;
    return pBlock;
}

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140F53E40
{
    int nFirst;
    First_140F53E40(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140F53E40
Ref_140F53E40* sub_0000000140F53E40(Ref_140F53E40* pResult, void* pOwner, Shared_140F53E40* pShared, First_140F53E40 tFirst, int nSecond)
{
    Block_140F53E40* pBlock;
    if (g_0000000141CF8060)
        pBlock = (Block_140F53E40*)g_0000000141CF8060(0x38, 8, 0);
    else
        pBlock = (Block_140F53E40*)sub_0000000140771E50(0x38, 8, 0);
    pBlock = pBlock ? Construct_140F53E40(pBlock, pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
