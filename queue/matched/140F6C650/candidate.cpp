extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CCD90[];   // 0x00000001416CCD90

inline void* operator new(unsigned long long, void* p) { return p; }

// A reference-counted object (only its counts are touched here).
struct Shared_140F6C650
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
};

// The counted base: counts, a self pointer, an owner and a shared object.
struct BlockBase_140F6C650
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    BlockBase_140F6C650* pSelf;             // 0x10
    void* pOwner;                           // 0x18
    Shared_140F6C650* pShared;              // 0x20

    BlockBase_140F6C650(void* owner, Shared_140F6C650* shared)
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

// The block made here: the base plus two ints and three pointers.
struct Block_140F6C650 : BlockBase_140F6C650
{
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* apExtra[3];                       // 0x30

    Block_140F6C650(void* owner, Shared_140F6C650* shared, int first, int second) : BlockBase_140F6C650(owner, shared)
    {
        nSecond = second;
        nFirst = first;
        pVtbl = g_00000001416CCD90;
        apExtra[0] = 0;
        apExtra[1] = 0;
        apExtra[2] = 0;
    }
};

struct Ref_140F6C650
{
    Block_140F6C650* pBlock;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140F6C650
{
    int nFirst;
    First_140F6C650(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140F6C650
Ref_140F6C650* sub_0000000140F6C650(Ref_140F6C650* pResult, void* pOwner, Shared_140F6C650* pShared, First_140F6C650 tFirst, int nSecond)
{
    void* pMem;
    if (g_0000000141CF8060)
        pMem = g_0000000141CF8060(0x48, 8, 0);
    else
        pMem = sub_0000000140771E50(0x48, 8, 0);
    Block_140F6C650* pBlock = pMem ? new (pMem) Block_140F6C650(pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
