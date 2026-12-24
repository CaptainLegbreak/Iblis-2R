extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417B9478[];   // 0x00000001417B9478

inline void* operator new(unsigned long long, void* p) { return p; }

// A reference-counted object (only its counts are touched here).
struct Shared_140FBF680
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
};

struct Listener_140FBF680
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
struct BlockBase_140FBF680
{
    const void* volatile pVtbl;             // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    BlockBase_140FBF680* pSelf;             // 0x10
    void* pOwner;                           // 0x18
    Shared_140FBF680* pShared;              // 0x20

    BlockBase_140FBF680(void* owner, Shared_140FBF680* shared)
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
struct Block_140FBF680 : BlockBase_140FBF680
{
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* apExtra[4];                       // 0x30

    Block_140FBF680(void* owner, Shared_140FBF680* shared, int first, int second) : BlockBase_140FBF680(owner, shared)
    {
        nSecond = second;
        nFirst = first;
        pVtbl = g_00000001417B9478;
        apExtra[0] = 0;
        apExtra[1] = 0;
        apExtra[2] = 0;
        apExtra[3] = 0;
        if (pShared)
            reinterpret_cast<Listener_140FBF680*>(pShared)->Notify(nSecond);
    }
};

struct Ref_140FBF680
{
    Block_140FBF680* pBlock;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct First_140FBF680
{
    int nFirst;
    First_140FBF680(int nFirstIn) : nFirst(nFirstIn) {}
};

// Makes the block and returns a reference to it (null when the allocation fails).
// 0x0000000140FBF680
Ref_140FBF680* sub_0000000140FBF680(Ref_140FBF680* pResult, void* pOwner, Shared_140FBF680* pShared, First_140FBF680 tFirst, int nSecond)
{
    void* pMem;
    if (g_0000000141DE7268)
        pMem = g_0000000141DE7268(0x50, 8, 0);
    else
        pMem = sub_00000001407E2F70(0x50, 8, 0);
    Block_140FBF680* pBlock = pMem ? new (pMem) Block_140FBF680(pOwner, pShared, tFirst.nFirst, nSecond) : 0;
    pResult->pBlock = pBlock;
    if (pBlock)
        _InterlockedIncrement(&pBlock->nUses);
    return pResult;
}
