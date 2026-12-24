// Drops the pending web sockets that were taken more than three seconds ago or are closed, and returns how many went.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ISocket_141319A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsOpen();
};
struct RefCount_141319A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long nCount = nUses;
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
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct SocketRef_141319A70
{
    ISocket_141319A70* pObject;             // 0x00
    RefCount_141319A70* pRep;               // 0x08

    SocketRef_141319A70(const SocketRef_141319A70& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    ~SocketRef_141319A70()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Pair_141319A70
{
    SocketRef_141319A70 tSocket;            // 0x00
    int nTaken;                             // 0x10
};
struct Node_141319A70
{
    Node_141319A70* pNext;                  // 0x00
    Pair_141319A70 tPair;                   // 0x08
};

struct Iterator_141319A70
{
    Node_141319A70* pNode;                  // 0x00
    Node_141319A70** ppBucket;              // 0x08
    Node_141319A70** ppEnd;                 // 0x10

    Iterator_141319A70& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
};

// The check handed to the walk: captures the current time by reference.
struct ExpiryCheck_14131A620
{
    int* pNow;

    bool operator()(const Pair_141319A70& tPair) const
    {
        SocketRef_141319A70 tSocket(tPair.tSocket);
        return (unsigned)(*pNow - tPair.nTaken) > 3000 ? true : !tSocket.pObject->IsOpen();
    }
};

struct Map_141319A70
{
    unsigned long long nBuckets;            // 0x00
    Node_141319A70** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_141319A70 Begin()
    {
        if (ppBuckets)
        {
            Iterator_141319A70 it;
            it.pNode = *ppBuckets;
            it.ppBucket = ppBuckets;
            it.ppEnd = ppBuckets + nBuckets;
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return End();
    }
    Iterator_141319A70 End()
    {
        Iterator_141319A70 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_141319A70 Erase(const Iterator_141319A70& tWhere)
    {
        Node_141319A70** ppBucket = tWhere.ppBucket;
        Node_141319A70** ppLink = ppBucket;
        for (Node_141319A70* pNode = *ppLink; pNode; pNode = *ppLink)
        {
            if (pNode == tWhere.pNode)
            {
                Iterator_141319A70 tNext;
                tNext.pNode = pNode;
                tNext.ppBucket = ppBucket;
                tNext.ppEnd = ppBuckets + nBuckets;
                ++tNext;
                Node_141319A70* pNext = pNode->pNext;
                pNode->~Node_141319A70();
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nCount;
                return tNext;
            }
            ppLink = &pNode->pNext;
        }
        return End();
    }
};

// iblis: differs the count it returns isn't used by its caller, whose unit declares it void
// 0x0000000141319A70
unsigned long long sub_0000000141319A70(void* pList, ExpiryCheck_14131A620* pCheck)
{
    Map_141319A70* pMap = (Map_141319A70*)pList;
    unsigned long long nErased = 0;
    for (Iterator_141319A70 it = pMap->Begin(); it.pNode != nullptr; )
    {
        if ((*pCheck)(it.pNode->tPair))
        {
            it = pMap->Erase(it);
            ++nErased;
        }
        else
            ++it;
    }
    return nErased;
}
