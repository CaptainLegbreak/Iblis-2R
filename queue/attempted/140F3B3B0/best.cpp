extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CBEA0[];   // 0x00000001416CBEA0

inline void* operator new(unsigned long long, void* p) { return p; }

// A reference-counted object (only its counts are touched here).
struct Shared_140F3B3B0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
};

struct Listener_140F3B3B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Notify(int nValue);        // +0x80
};
// The counted base: counts, a self pointer, an owner and a shared object.
struct BlockBase_140F3B3B0
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    BlockBase_140F3B3B0* pSelf;             // 0x10
    void* pOwner;                           // 0x18
    Shared_140F3B3B0* pShared;              // 0x20

    BlockBase_140F3B3B0(void* owner, Shared_140F3B3B0* shared)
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
struct Block_140F3B3B0 : BlockBase_140F3B3B0
{
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* apExtra[4];                       // 0x30

    Block_140F3B3B0(void* owner, Shared_140F3B3B0* shared, int first, int second) : BlockBase_140F3B3B0(owner, shared)
    {
        nSecond = second;
        nFirst = first;
        pVtbl = g_00000001416CBEA0;
        apExtra[0] = 0;
        apExtra[1] = 0;
        apExtra[2] = 0;
        apExtra[3] = 0;
        if (pShared)
            reinterpret_cast<Listener_140F3B3B0*>(pShared)->Notify(nSecond);
    }
};

struct Ref_140F3B3B0
{
    Block_140F3B3B0* pBlock;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140F3B3B0
{
    int nFirst;
    First_140F3B3B0(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140F3B3B0
Ref_140F3B3B0* sub_0000000140F3B3B0(Ref_140F3B3B0* pResult, void* pOwner, Shared_140F3B3B0* pShared, First_140F3B3B0 tFirst, int nSecond)
{
    void* pMem;
    if (g_0000000141CF8060)
        pMem = g_0000000141CF8060(0x50, 8, 0);
    else
        pMem = sub_0000000140771E50(0x50, 8, 0);
    Block_140F3B3B0* pBlock = pMem ? new (pMem) Block_140F3B3B0(pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
