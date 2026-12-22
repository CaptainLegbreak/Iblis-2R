extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_141325E30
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

inline bool IncrementIfNonZero_141325E30(RefCount_141325E30* pRep)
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
struct Handle_141325E30
{
    void* pObject;                  // 0x00
    RefCount_141325E30* pRep;       // 0x08

    Handle_141325E30(const Handle_141325E30& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !IncrementIfNonZero_141325E30(pRep))
            pObject = nullptr;
    }

    Handle_141325E30(Handle_141325E30&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    ~Handle_141325E30()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct Owner_141325E30
{
    void* p00;
    void* pTarget;      // 0x08
};

void sub_000000014131DDA0(void* pTarget, void* pFirst, void* pSecond, Handle_141325E30 tHandle);   // 0x000000014131DDA0

inline void Forward_141325E30(void* pTarget, void* pFirst, void* pSecond, const Handle_141325E30& tHandle)
{
    sub_000000014131DDA0(pTarget, pFirst, pSecond, tHandle);
}

// 0x0000000141325E30
void sub_0000000141325E30(Owner_141325E30* pThis, void** ppFirst, void** ppSecond, Handle_141325E30&& tHandle)
{
    Handle_141325E30 tLocal(static_cast<Handle_141325E30&&>(tHandle));
    Forward_141325E30(pThis->pTarget, *ppFirst, *ppSecond, tLocal);
}
