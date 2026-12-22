// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);

struct Key_1414E3350;
struct Node_1414E3350;
struct Iterator_1414E3350
{
    Node_1414E3350* pNode;        // 0x00
    Node_1414E3350** ppBucket;    // 0x08
    Node_1414E3350** ppEnd;       // 0x10
};
struct Map_1414E3350
{
    unsigned long long nBuckets;      // 0x00
    Node_1414E3350** ppBuckets;       // 0x08

    Iterator_1414E3350 Find(const Key_1414E3350* pKey);   // 0x00000001414E3350
};

struct RefCount_1414E2E40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_1414E2E40(RefCount_1414E2E40* pRep)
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
struct Weak_1414E2E40
{
    void* pObject;                          // 0x00
    RefCount_1414E2E40* pRep;               // 0x08
};

// A shared pointer: the object and its reference counts.
struct Shared_1414E2E40
{
    void* pObject;                          // 0x00
    RefCount_1414E2E40* pRep;               // 0x08

    Shared_1414E2E40() : pObject(nullptr), pRep(nullptr) {}
    explicit Shared_1414E2E40(const Weak_1414E2E40& tWeak)
    {
        pObject = tWeak.pObject;
        pRep = tWeak.pRep;
        if (pRep && !IncrementIfNonZero_1414E2E40(pRep))
            pObject = nullptr;
    }
    Shared_1414E2E40(const Shared_1414E2E40& tOther) { LockFrom(tOther.pObject, tOther.pRep); }
    // Takes a strong reference from another pair of pointers, if the object is still alive.
    void LockFrom(void* pFromObject, RefCount_1414E2E40* pFromRep)
    {
        pObject = pFromObject;
        pRep = pFromRep;
        if (pFromRep && !IncrementIfNonZero_1414E2E40(pFromRep))
            pObject = nullptr;
    }
    ~Shared_1414E2E40()
    {
        RefCount_1414E2E40* pRepCopy = pRep;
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

struct Entry_1414E2E40
{
    char pad00[0x88];
    Weak_1414E2E40 tWeak;                   // 0x88
};

struct Cache_1414E2E40
{
    char pad00[0x68];
    _RTL_SRWLOCK_STUB tLock;                // 0x68
    Map_1414E3350 tMap;                     // 0x70

    Shared_1414E2E40 sub_00000001414E2E40(const Key_1414E3350* pKey);
};

// Looks the key up under the lock and returns a strong reference to its object, empty when absent or expired.
// 0x00000001414E2E40
Shared_1414E2E40 Cache_1414E2E40::sub_00000001414E2E40(const Key_1414E3350* pKey)
{
    AcquireSRWLockExclusive(&tLock);
    Iterator_1414E3350 tIt = tMap.Find(pKey);
    Entry_1414E2E40* pEntry = (Entry_1414E2E40*)tIt.pNode;
    Shared_1414E2E40 tResult = pEntry ? Shared_1414E2E40(Shared_1414E2E40(pEntry->tWeak)) : Shared_1414E2E40();
    ReleaseSRWLockExclusive(&tLock);
    return tResult;
}
