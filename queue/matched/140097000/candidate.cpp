// shared_ptr move assignment: takes the other pointer's object and count, empties it, then releases the old count.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

class RefCount_140097000
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};

struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08
};

// 0x0000000140097000
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pOther]() mutable -> SharedPtr_140097000*
    {
        auto& pOther2 = pOther;
        void* pObject = pOther2->pObject;
        RefCount_140097000* pRep = pOther2->pRep;
        pOther2->pObject = nullptr;
        pOther2->pRep = nullptr;
        pThis->pObject = pObject;
        RefCount_140097000* pOld = pThis->pRep;
        pThis->pRep = pRep;
        if (pOld)
            pOld->DecrementUses();
        return pThis;
    }();
}
