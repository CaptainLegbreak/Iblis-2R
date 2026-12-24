// Takes strong references to the two objects this one watches (each empty if its object is gone), hands a copy of
// the first and the second to 0x140588770, then drops both references. Always returns true.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

inline bool IncrementIfNonZero_140588DD0(RefCount_00000001407D5F40* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A weak reference: the object and its count block.
struct WeakPtr_140588DD0
{
    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

// A strong reference taken from a weak one, or copied from another strong one the same way: the object pointer is
// cleared when the object is already gone.
struct SharedPtr_140588DD0
{
    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08

    explicit SharedPtr_140588DD0(const WeakPtr_140588DD0& tWeak) : pObject(tWeak.pObject), pRefCount(tWeak.pRefCount)
    {
        if (pRefCount && !IncrementIfNonZero_140588DD0(pRefCount))
            pObject = nullptr;
    }
    SharedPtr_140588DD0(const SharedPtr_140588DD0& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !IncrementIfNonZero_140588DD0(pRefCount))
            pObject = nullptr;
    }
    ~SharedPtr_140588DD0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

void sub_0000000140588770(SharedPtr_140588DD0 tFirst, const SharedPtr_140588DD0& tSecond);   // 0x0000000140588770

// The two strong references, released together by 0x1404DCC80.
struct Pair_140588DD0
{
    SharedPtr_140588DD0 tFirst;                 // 0x00
    SharedPtr_140588DD0 tSecond;                // 0x10
};

struct Watcher_140588DD0
{
    void* p00;                                  // 0x00
    WeakPtr_140588DD0 tFirst;                   // 0x08
    WeakPtr_140588DD0 tSecond;                  // 0x18

    bool Notify();
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// 0x0000000140588DD0
bool Watcher_140588DD0::Notify()
{
    // non-original view: storage for the pair, released through its out-of-line destructor 0x1404DCC80
    struct { WeakPtr_140588DD0 tFirst, tSecond; } tStorage;
    Pair_140588DD0* pPair = reinterpret_cast<Pair_140588DD0*>(&tStorage);
    new (&pPair->tFirst) SharedPtr_140588DD0(tFirst);
    new (&pPair->tSecond) SharedPtr_140588DD0(tSecond);
    sub_0000000140588770(pPair->tFirst, pPair->tSecond);
    sub_00000001404DCC80(reinterpret_cast<Object_00000001404DCC80*>(pPair));
    return true;
}
