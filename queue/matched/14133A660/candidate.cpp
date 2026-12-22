// Calls a stored callback (a tagged pointer: low bit set means it points at the real one) with two values and a
// strong copy of the given shared reference (empty if its object is gone), then drops the copy and the reference.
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

inline bool IncrementIfNonZero_14133A660(RefCount_0000000140847080* pRep)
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

// The shared reference as the caller passes it.
struct SharedPtr_14133A660
{
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08

    ~SharedPtr_14133A660()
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

// The copy handed to the callback: taken the way a weak reference is locked.
struct SharedArg_14133A660
{
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08

    explicit SharedArg_14133A660(const SharedPtr_14133A660& tFrom) : pObject(tFrom.pObject), pRefCount(tFrom.pRefCount)
    {
        if (pRefCount && !IncrementIfNonZero_14133A660(pRefCount))
            pObject = nullptr;
    }
    ~SharedArg_14133A660()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Callback_14133A660
{
    virtual void Slot0();
    virtual void Invoke(void** ppFirst, void** ppSecond, SharedArg_14133A660* pShared);
};

struct CallbackRef_14133A660
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Callback_14133A660* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Callback_14133A660*>(nTagged & ~1ull);
        return reinterpret_cast<Callback_14133A660*>(const_cast<CallbackRef_14133A660*>(this));
    }
};

struct Owner_14133A660
{
    void sub_000000014133A660(const CallbackRef_14133A660& tCallback, void* pFirst, void* pSecond, SharedPtr_14133A660 tShared);
};

// 0x000000014133A660
void Owner_14133A660::sub_000000014133A660(const CallbackRef_14133A660& tCallback, void* pFirst, void* pSecond, SharedPtr_14133A660 tShared)
{
    SharedArg_14133A660 tCopy(tShared);
    void* pSecondArg = pSecond;
    void* pFirstArg = pFirst;
    tCallback.Get()->Invoke(&pFirstArg, &pSecondArg, &tCopy);
}
