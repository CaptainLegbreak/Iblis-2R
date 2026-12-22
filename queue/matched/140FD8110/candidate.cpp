extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417B9EF0[];   // 0x00000001417B9EF0

// A reference-counted object (only its counts are touched here).
struct Shared_140FD8110
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
};

// A reference-counted block that points at itself and holds an owner, a shared object and two ints.
struct Block_140FD8110
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Block_140FD8110* pSelf;                 // 0x10
    void* pOwner;                           // 0x18
    Shared_140FD8110* pShared;              // 0x20
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* pExtra;                           // 0x30
};

struct Ref_140FD8110
{
    Block_140FD8110* pBlock;
};

static inline Block_140FD8110* Construct_140FD8110(Block_140FD8110* pBlock, void* pOwner, Shared_140FD8110* pShared, int nFirst, int nSecond)
{
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_00000001417BC638;
    pBlock->pSelf = pBlock;
    pBlock->pOwner = pOwner;
    pBlock->pShared = pShared;
    if (pShared)
        _InterlockedIncrement(&pShared->nUses);
    pBlock->nSecond = nSecond;
    pBlock->nFirst = nFirst;
    pBlock->pVtbl = g_00000001417B9EF0;
    pBlock->pExtra = 0;
    return pBlock;
}

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140FD8110
{
    int nFirst;
    First_140FD8110(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140FD8110
Ref_140FD8110* sub_0000000140FD8110(Ref_140FD8110* pResult, void* pOwner, Shared_140FD8110* pShared, First_140FD8110 tFirst, int nSecond)
{
    Block_140FD8110* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_140FD8110*)g_0000000141DE7268(0x38, 8, 0);
    else
        pBlock = (Block_140FD8110*)sub_00000001407E2F70(0x38, 8, 0);
    pBlock = pBlock ? Construct_140FD8110(pBlock, pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
