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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ISocket_1413A87B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsOpen();
};
struct RefCount_1413A87B0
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
struct SocketRef_1413A87B0
{
    ISocket_1413A87B0* pObject;             // 0x00
    RefCount_1413A87B0* pRep;               // 0x08

    SocketRef_1413A87B0(const SocketRef_1413A87B0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    ~SocketRef_1413A87B0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Pair_1413A87B0
{
    SocketRef_1413A87B0 tSocket;            // 0x00
    int nTaken;                             // 0x10
};
struct Node_1413A87B0
{
    Node_1413A87B0* pNext;                  // 0x00
    Pair_1413A87B0 tPair;                   // 0x08
};

struct Iterator_1413A87B0
{
    Node_1413A87B0* pNode;                  // 0x00
    Node_1413A87B0** ppBucket;              // 0x08
    Node_1413A87B0** ppEnd;                 // 0x10

    Iterator_1413A87B0& operator++()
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
struct ExpiryCheck_1413A9360
{
    int* pNow;

    bool operator()(const Pair_1413A87B0& tPair) const
    {
        SocketRef_1413A87B0 tSocket(tPair.tSocket);
        return (unsigned)(*pNow - tPair.nTaken) > 3000 ? true : !tSocket.pObject->IsOpen();
    }
};

struct Map_1413A87B0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413A87B0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1413A87B0 Begin()
    {
        if (ppBuckets)
        {
            Iterator_1413A87B0 it;
            it.pNode = *ppBuckets;
            it.ppBucket = ppBuckets;
            it.ppEnd = ppBuckets + nBuckets;
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return End();
    }
    Iterator_1413A87B0 End()
    {
        Iterator_1413A87B0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1413A87B0 Erase(const Iterator_1413A87B0& tWhere)
    {
        Node_1413A87B0** ppBucket = tWhere.ppBucket;
        Node_1413A87B0** ppLink = ppBucket;
        for (Node_1413A87B0* pNode = *ppLink; pNode; pNode = *ppLink)
        {
            if (pNode == tWhere.pNode)
            {
                Iterator_1413A87B0 tNext;
                tNext.pNode = pNode;
                tNext.ppBucket = ppBucket;
                tNext.ppEnd = ppBuckets + nBuckets;
                ++tNext;
                Node_1413A87B0* pNext = pNode->pNext;
                pNode->~Node_1413A87B0();
                sub_0000000140BB4BD0()->Free(pNode);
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
// 0x00000001413A87B0
unsigned long long sub_00000001413A87B0(void* pList, ExpiryCheck_1413A9360* pCheck)
{
    Map_1413A87B0* pMap = (Map_1413A87B0*)pList;
    unsigned long long nErased = 0;
    for (Iterator_1413A87B0 it = pMap->Begin(); it.pNode != nullptr; )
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
