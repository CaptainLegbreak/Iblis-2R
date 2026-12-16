// Stores a weak reference to the shared object passed by value, dropping the old weak reference, then releases the by-value shared reference.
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

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nWeaksBefore = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nWeaksBefore - 1 == 0)
                DeleteThis();
        }
    }
    void DecWeakRef()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};

struct SharedPtr_140856BF0
{
    void* pObject;
    RefCount_0000000140847080* pRep;
    ~SharedPtr_140856BF0()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct WeakPtr_140856BF0
{
    void* pObject;
    RefCount_0000000140847080* pRep;
    WeakPtr_140856BF0(const SharedPtr_140856BF0& tShared) : pObject(tShared.pObject), pRep(tShared.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~WeakPtr_140856BF0()
    {
        if (pRep)
            pRep->DecWeakRef();
    }
    WeakPtr_140856BF0& operator=(const SharedPtr_140856BF0& tShared)
    {
        WeakPtr_140856BF0(tShared).Swap(*this);
        return *this;
    }
    void Swap(WeakPtr_140856BF0& tOther)
    {
        void* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_0000000140847080* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }
};

struct Object_140856BF0
{
    char unk0x00[0x38];
    WeakPtr_140856BF0 tWeak;                // 0x38
};

// 0x0000000140856BF0
void sub_0000000140856BF0(Object_140856BF0* pThis, SharedPtr_140856BF0 tShared)
{
    pThis->tWeak = tShared;
}
