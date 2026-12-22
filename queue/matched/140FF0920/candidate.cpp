extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417BA348[];   // 0x00000001417BA348

inline void* operator new(unsigned long long, void* p) { return p; }

// A reference-counted object (only its counts are touched here).
struct Shared_140FF0920
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
};

// The counted base: counts, a self pointer, an owner and a shared object.
struct BlockBase_140FF0920
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    BlockBase_140FF0920* pSelf;             // 0x10
    void* pOwner;                           // 0x18
    Shared_140FF0920* pShared;              // 0x20

    BlockBase_140FF0920(void* owner, Shared_140FF0920* shared)
    {
        nUses = 0;
        nWeaks = 0;
        pVtbl = g_00000001417BC638;
        pSelf = this;
        pOwner = owner;
        pShared = shared;
        if (shared)
            _InterlockedIncrement(&shared->nUses);
    }
};

// The block made here: the base plus two ints and three pointers.
struct Block_140FF0920 : BlockBase_140FF0920
{
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* apExtra[3];                       // 0x30

    Block_140FF0920(void* owner, Shared_140FF0920* shared, int first, int second) : BlockBase_140FF0920(owner, shared)
    {
        nSecond = second;
        nFirst = first;
        pVtbl = g_00000001417BA348;
        apExtra[0] = 0;
        apExtra[1] = 0;
        apExtra[2] = 0;
    }
};

struct Ref_140FF0920
{
    Block_140FF0920* pBlock;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140FF0920
{
    int nFirst;
    First_140FF0920(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140FF0920
Ref_140FF0920* sub_0000000140FF0920(Ref_140FF0920* pResult, void* pOwner, Shared_140FF0920* pShared, First_140FF0920 tFirst, int nSecond)
{
    void* pMem;
    if (g_0000000141DE7268)
        pMem = g_0000000141DE7268(0x48, 8, 0);
    else
        pMem = sub_00000001407E2F70(0x48, 8, 0);
    Block_140FF0920* pBlock = pMem ? new (pMem) Block_140FF0920(pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
