extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_1413260A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void DecWeak()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

inline bool IncrementIfNonZero_1413260A0(RefCount_1413260A0* pRep)
{
    for (long nCount = pRep->nUses; nCount != 0;)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A reference made strong on copy: the object pointer is cleared when the count is already zero.
struct Handle_1413260A0
{
    void* pObject;                  // 0x00
    RefCount_1413260A0* pRep;       // 0x08

    Handle_1413260A0(const Handle_1413260A0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !IncrementIfNonZero_1413260A0(pRep))
            pObject = nullptr;
    }

    Handle_1413260A0(Handle_1413260A0&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    ~Handle_1413260A0()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct Owner_1413260A0
{
    void* p00;
    void* pTarget;      // 0x08
};

void sub_000000014131CDE0(void* pTarget, void* pFirst, void* pSecond, Handle_1413260A0 tHandle);   // 0x000000014131CDE0

inline void Forward_1413260A0(void* pTarget, void* pFirst, void* pSecond, const Handle_1413260A0& tHandle)
{
    sub_000000014131CDE0(pTarget, pFirst, pSecond, tHandle);
}

// 0x00000001413260A0
void sub_00000001413260A0(Owner_1413260A0* pThis, void** ppFirst, void** ppSecond, Handle_1413260A0&& tHandle)
{
    Handle_1413260A0 tLocal(static_cast<Handle_1413260A0&&>(tHandle));
    Forward_1413260A0(pThis->pTarget, *ppFirst, *ppSecond, tLocal);
}
