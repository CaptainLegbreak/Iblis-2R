extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CC768[];   // 0x00000001416CC768

inline void* operator new(unsigned long long, void* p) { return p; }

// A reference-counted object (only its counts are touched here).
struct Shared_140F50150
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    char aUnknown00C[0x144];                // 0x0C
    int nCount150;                          // 0x150
};

// The counted base: counts, a self pointer, an owner and a shared object.
struct BlockBase_140F50150
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    BlockBase_140F50150* pSelf;             // 0x10
    void* pOwner;                           // 0x18
    Shared_140F50150* pShared;              // 0x20

    BlockBase_140F50150(void* owner, Shared_140F50150* shared)
    {
        nUses = 0;
        nWeaks = 0;
        pVtbl = g_00000001416CF058;
        pSelf = this;
        pOwner = owner;
        pShared = shared;
        if (shared)
            _InterlockedIncrement(&shared->nUses);
    }
};

// The block made here: the base plus two ints, a pointer and a count, which is the shared object's own when there is one.
struct Block_140F50150 : BlockBase_140F50150
{
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* pExtra;                           // 0x30
    int nCount;                             // 0x38
    int nUnknown3C;                         // 0x3C

    Block_140F50150(void* owner, Shared_140F50150* tShared, int first, int second) : BlockBase_140F50150(owner, tShared)
    {
        nSecond = second;
        nFirst = first;
        pVtbl = g_00000001416CC768;
        pExtra = 0;
        nCount = 1;
        Shared_140F50150* const& rShared = pShared;
        if (rShared)
            nCount = rShared->nCount150;
    }
};

struct Ref_140F50150
{
    Block_140F50150* pBlock;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140F50150
{
    int nFirst;
    First_140F50150(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140F50150
Ref_140F50150* sub_0000000140F50150(Ref_140F50150* pResult, void* pOwner, Shared_140F50150* pShared, First_140F50150 tFirst, int nSecond)
{
    void* pMem;
    if (g_0000000141CF8060)
        pMem = g_0000000141CF8060(0x40, 8, 0);
    else
        pMem = sub_0000000140771E50(0x40, 8, 0);
    Block_140F50150* pBlock = pMem ? new (pMem) Block_140F50150(pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
