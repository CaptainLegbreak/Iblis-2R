extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

class RefCount_1400869B0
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

struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) SharedPtr_1400869B0* OwnedPair_14050F400(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
// iblis: differs this unit declares it on its own view of the same types

struct Entry_1405315E0
{
    SharedPtr_1400869B0 tObject;            // 0x00
    int nValue;                             // 0x10
    enum class E : unsigned char { A }; E bFirst;  E bSecond;

    Entry_1405315E0(Entry_1405315E0&& tOther)
    {
        tObject.pObject = tOther.tObject.pObject;
        tObject.pRep = tOther.tObject.pRep;
        tOther.tObject.pObject = nullptr;
        tOther.tObject.pRep = nullptr;
        nValue = tOther.nValue;
        bFirst = tOther.bFirst;
        bSecond = tOther.bSecond;
    }
    Entry_1405315E0& operator=(Entry_1405315E0&& tOther)
    {
        OwnedPair_14050F400(&tObject, &tOther.tObject);
        nValue = tOther.nValue;
        bFirst = tOther.bFirst;
        bSecond = tOther.bSecond;
        return *this;
    }
    ~Entry_1405315E0()
    {
        if (tObject.pRep)
        {
            if (_InterlockedExchangeAdd(&tObject.pRep->nUses, -1) == 1)
            {
                RefCount_1400869B0* p = tObject.pRep;
                p->Destroy();
                long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (n - 1 == 0)
                    tObject.pRep->DeleteThis();
            }
        }
    }
};

struct List_1405315E0
{
    char aUnknown00[0x38];
    Entry_1405315E0* pEntries;              // 0x38
};

// Swaps two entries of the list.
// 0x00000001405315E0
void sub_00000001405315E0(List_1405315E0* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1405315E0& tSecond = pList->pEntries[nSecond];
    Entry_1405315E0& tFirst = pList->pEntries[nFirst];
    Entry_1405315E0 tTemp((Entry_1405315E0&&)tFirst);
    tFirst = (Entry_1405315E0&&)tSecond;
    tSecond = (Entry_1405315E0&&)tTemp;
}
