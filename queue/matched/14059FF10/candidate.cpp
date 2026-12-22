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

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) SharedPtr_140097000* OwnedPair_14057DE10(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
// iblis: differs this unit declares it on its own view of the same types

struct Entry_14059FF10
{
    SharedPtr_140097000 tObject;            // 0x00
    int nValue;                             // 0x10
    enum class E : unsigned char { A }; E bFirst;  E bSecond;

    Entry_14059FF10(Entry_14059FF10&& tOther)
    {
        tObject.pObject = tOther.tObject.pObject;
        tObject.pRep = tOther.tObject.pRep;
        tOther.tObject.pObject = nullptr;
        tOther.tObject.pRep = nullptr;
        nValue = tOther.nValue;
        bFirst = tOther.bFirst;
        bSecond = tOther.bSecond;
    }
    Entry_14059FF10& operator=(Entry_14059FF10&& tOther)
    {
        OwnedPair_14057DE10(&tObject, &tOther.tObject);
        nValue = tOther.nValue;
        bFirst = tOther.bFirst;
        bSecond = tOther.bSecond;
        return *this;
    }
    ~Entry_14059FF10()
    {
        if (tObject.pRep)
        {
            if (_InterlockedExchangeAdd(&tObject.pRep->nUses, -1) == 1)
            {
                RefCount_140097000* p = tObject.pRep;
                p->Destroy();
                long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (n - 1 == 0)
                    tObject.pRep->DeleteThis();
            }
        }
    }
};

struct List_14059FF10
{
    char aUnknown00[0x38];
    Entry_14059FF10* pEntries;              // 0x38
};

// Swaps two entries of the list.
// 0x000000014059FF10
void sub_000000014059FF10(List_14059FF10* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14059FF10& tSecond = pList->pEntries[nSecond];
    Entry_14059FF10& tFirst = pList->pEntries[nFirst];
    Entry_14059FF10 tTemp((Entry_14059FF10&&)tFirst);
    tFirst = (Entry_14059FF10&&)tSecond;
    tSecond = (Entry_14059FF10&&)tTemp;
}
