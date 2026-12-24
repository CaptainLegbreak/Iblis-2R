// Finds an object by its id in the owner's hash table and hands out a counted reference to it. With the filter on, an
// object that the check accepts is not handed out.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct RefCount_14089E520
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;     // 0x08
    long nWeaks;    // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        _ReadWriteBarrier();
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

struct Handle_14089E520
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08

    Handle_14089E520() : pObject(nullptr), pControl(nullptr) {}
    Handle_14089E520(const Handle_14089E520& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !((RefCount_14089E520*)pControl)->IncrefNz())
            pObject = nullptr;
    }
    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660
    void Reset()
    {
        pObject = nullptr;
        _ReadWriteBarrier();
        RefCount_14089E520* pOld = (RefCount_14089E520*)pControl;
        pControl = nullptr;
        if (pOld)
            pOld->Release();
    }
    ~Handle_14089E520() {}
};

struct Node_1404EB430
{
    Node_1404EB430* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    unsigned long long n10;                 // 0x10
    Handle_14089E520 tValue;                // 0x18
};

struct Map_1404EB430
{
    unsigned long long nBuckets;            // 0x00
    Node_1404EB430** pBuckets;              // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1404EB430* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return nullptr;
        Node_1404EB430** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1404EB430* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Owner_1404EB430
{
    char unk000[0xF38];
    Map_1404EB430 tObjects;                 // 0xF38

    Handle_14089E520 sub_00000001404EB430(unsigned long long nId, bool bFilter);
};

// The first argument is one the callee never reads: link-time code generation dropped it.
bool sub_00000001404EE240(Owner_1404EB430* pUnused, Handle_14089E520* pHandle);   // 0x00000001404EE240

// 0x00000001404EB430
Handle_14089E520 Owner_1404EB430::sub_00000001404EB430(unsigned long long nId, bool bFilter)
{
    Handle_14089E520 tResult;
    if (nId)
    {
        if (Node_1404EB430* pNode = tObjects.Find(nId))
        {
            tResult = pNode->tValue;
            if (bFilter)
            {
                Handle_14089E520 tCopy(tResult);
                if (sub_00000001404EE240(nullptr, &tCopy))
                    tResult.Reset();
            }
        }
    }
    return tResult;
}
