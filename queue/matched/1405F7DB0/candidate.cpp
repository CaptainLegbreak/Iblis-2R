// Takes strong references to the two objects this one watches (each empty if its object is gone), hands a copy of
// the first, the second and the value kept with them to 0x1405F7010, then drops both references. Always returns true.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

inline bool IncrementIfNonZero_1405F7DB0(RefCount_0000000140847080* pRep)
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
struct WeakPtr_1405F7DB0
{
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

// A strong reference taken from a weak one, or copied from another strong one the same way: the object pointer is
// cleared when the object is already gone.
struct SharedPtr_000000014054B4E0
{
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08

    explicit SharedPtr_000000014054B4E0(const WeakPtr_1405F7DB0& tWeak) : pObject(tWeak.pObject), pRefCount(tWeak.pRefCount)
    {
        if (pRefCount && !IncrementIfNonZero_1405F7DB0(pRefCount))
            pObject = nullptr;
    }
    SharedPtr_000000014054B4E0(const SharedPtr_000000014054B4E0& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !IncrementIfNonZero_1405F7DB0(pRefCount))
            pObject = nullptr;
    }
    ~SharedPtr_000000014054B4E0()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

void sub_00000001405F7010(SharedPtr_000000014054B4E0 tFirst, const SharedPtr_000000014054B4E0& tSecond, int nValue);   // 0x00000001405F7010

// The two strong references, released together by 0x14054B4E0.
struct Pair_1405F7DB0
{
    SharedPtr_000000014054B4E0 tFirst;                 // 0x00
    SharedPtr_000000014054B4E0 tSecond;                // 0x10
    int nValue;                                 // 0x20
};

struct Watcher_1405F7DB0
{
    void* p00;                                  // 0x00
    WeakPtr_1405F7DB0 tFirst;                   // 0x08
    WeakPtr_1405F7DB0 tSecond;                  // 0x18
    int nValue;                                 // 0x28

    bool Notify();
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// 0x00000001405F7DB0
bool Watcher_1405F7DB0::Notify()
{
    // non-original view: storage for the pair, released through its out-of-line destructor 0x14054B4E0
    struct { WeakPtr_1405F7DB0 tFirst, tSecond; int nValue; } tStorage;
    Pair_1405F7DB0* pPair = reinterpret_cast<Pair_1405F7DB0*>(&tStorage);
    new (&pPair->tFirst) SharedPtr_000000014054B4E0(tFirst);
    new (&pPair->tSecond) SharedPtr_000000014054B4E0(tSecond);
    const int nPassed = nValue;
    pPair->nValue = nPassed;
    sub_00000001405F7010(pPair->tFirst, pPair->tSecond, nPassed);
    sub_000000014054B4E0(reinterpret_cast<Object_000000014054B4E0*>(pPair));
    return true;
}
