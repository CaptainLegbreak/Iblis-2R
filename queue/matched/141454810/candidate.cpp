// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);

struct Key_141454D20;
struct Node_141454D20;
struct Iterator_141454D20
{
    Node_141454D20* pNode;        // 0x00
    Node_141454D20** ppBucket;    // 0x08
    Node_141454D20** ppEnd;       // 0x10
};
struct Map_141454D20
{
    unsigned long long nBuckets;      // 0x00
    Node_141454D20** ppBuckets;       // 0x08

    Iterator_141454D20 Find(const Key_141454D20* pKey);   // 0x0000000141454D20
};

struct RefCount_141454810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_141454810(RefCount_141454810* pRep)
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

// A weak pointer: the object and its reference counts.
struct Weak_141454810
{
    void* pObject;                          // 0x00
    RefCount_141454810* pRep;               // 0x08
};

// A shared pointer: the object and its reference counts.
struct Shared_141454810
{
    void* pObject;                          // 0x00
    RefCount_141454810* pRep;               // 0x08

    Shared_141454810() : pObject(nullptr), pRep(nullptr) {}
    explicit Shared_141454810(const Weak_141454810& tWeak)
    {
        pObject = tWeak.pObject;
        pRep = tWeak.pRep;
        if (pRep && !IncrementIfNonZero_141454810(pRep))
            pObject = nullptr;
    }
    Shared_141454810(const Shared_141454810& tOther) { LockFrom(tOther.pObject, tOther.pRep); }
    // Takes a strong reference from another pair of pointers, if the object is still alive.
    void LockFrom(void* pFromObject, RefCount_141454810* pFromRep)
    {
        pObject = pFromObject;
        pRep = pFromRep;
        if (pFromRep && !IncrementIfNonZero_141454810(pFromRep))
            pObject = nullptr;
    }
    ~Shared_141454810()
    {
        RefCount_141454810* pRepCopy = pRep;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRepCopy->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRepCopy->DeleteThis();
            }
        }
    }
};

struct Entry_141454810
{
    char pad00[0x88];
    Weak_141454810 tWeak;                   // 0x88
};

struct Cache_141454810
{
    char pad00[0x68];
    _RTL_SRWLOCK_STUB tLock;                // 0x68
    Map_141454D20 tMap;                     // 0x70

    Shared_141454810 sub_0000000141454810(const Key_141454D20* pKey);
};

// Looks the key up under the lock and returns a strong reference to its object, empty when absent or expired.
// 0x0000000141454810
Shared_141454810 Cache_141454810::sub_0000000141454810(const Key_141454D20* pKey)
{
    AcquireSRWLockExclusive(&tLock);
    Iterator_141454D20 tIt = tMap.Find(pKey);
    Entry_141454810* pEntry = (Entry_141454810*)tIt.pNode;
    Shared_141454810 tResult = pEntry ? Shared_141454810(Shared_141454810(pEntry->tWeak)) : Shared_141454810();
    ReleaseSRWLockExclusive(&tLock);
    return tResult;
}
