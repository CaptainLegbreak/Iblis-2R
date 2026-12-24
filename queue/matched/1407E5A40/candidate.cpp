// Stores a weak reference to the shared object passed by value, dropping the old weak reference, then releases the by-value shared reference.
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

struct SharedPtr_1407E5A40
{
    void* pObject;
    RefCount_00000001407D5F40* pRep;
    ~SharedPtr_1407E5A40()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct WeakPtr_1407E5A40
{
    void* pObject;
    RefCount_00000001407D5F40* pRep;
    WeakPtr_1407E5A40(const SharedPtr_1407E5A40& tShared) : pObject(tShared.pObject), pRep(tShared.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~WeakPtr_1407E5A40()
    {
        if (pRep)
            pRep->DecWeakRef();
    }
    WeakPtr_1407E5A40& operator=(const SharedPtr_1407E5A40& tShared)
    {
        WeakPtr_1407E5A40(tShared).Swap(*this);
        return *this;
    }
    void Swap(WeakPtr_1407E5A40& tOther)
    {
        void* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_00000001407D5F40* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }
};

struct Object_1407E5A40
{
    char unk0x00[0x38];
    WeakPtr_1407E5A40 tWeak;                // 0x38
};

// 0x00000001407E5A40
void sub_00000001407E5A40(Object_1407E5A40* pThis, SharedPtr_1407E5A40 tShared)
{
    pThis->tWeak = tShared;
}
