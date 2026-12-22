// Under the registry's lock, forgets an entry: looks its id up in the by-key table, erases the id's record from the
// record table, then erases the by-key node itself.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Record_13A7D40;
void sub_00000001413A7D40(Record_13A7D40** ppOwner);   // 0x00000001413A7D40

class ILock_14138B680
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct LockGuard_14138B680
{
    ILock_14138B680* pLock;
    LockGuard_14138B680(ILock_14138B680* p) : pLock(p) { pLock->Lock(0); }
    ~LockGuard_14138B680() { pLock->Unlock(); }
};

inline unsigned long long HashKey_14138B680(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xff51afd7ed558ccdULL;
    nKey ^= nKey >> 33;
    nKey *= 0xc4ceb9fe1a85ec53ULL;
    nKey ^= nKey >> 33;
    return nKey;
}

struct IdNode_14138B680
{
    IdNode_14138B680* pNext;                // 0x00
    unsigned long long nKey;                // 0x08
    unsigned int nValue;                    // 0x10
};
struct RecordNode_14138B680
{
    RecordNode_14138B680* pNext;            // 0x00
    unsigned int nKey;                      // 0x08
    Record_13A7D40* pValue;                 // 0x10

    ~RecordNode_14138B680() { sub_00000001413A7D40(&pValue); }
};

template <class Node, class Key> struct Map_14138B680
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    struct Iterator
    {
        Node* pNode;
        Node** ppBucket;
        Node** ppEnd;
        Iterator(Node* pAt, Node** ppAt, Node** ppLast) : pNode(pAt), ppBucket(ppAt), ppEnd(ppLast) {}
    };

    static Node** FindLink(Node** ppLink, Key nKey)
    {
        for (Node* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return ppLink;
    }
    Iterator End() { return Iterator(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator Find(Key nKey)
    {
        if (!ppBuckets)
            return End();
        Node** ppBucket = Bucket(nKey);
        Node* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            return End();
        return Iterator(pNode, ppBucket, ppBuckets + nBucketCount);
    }
    Node** Bucket(Key nKey) { return &ppBuckets[HashKey_14138B680(nKey) & (nBucketCount - 1)]; }
    void Erase(const Key& nRef)
    {
        struct { Key aValue[1]; } tCopy;   // the key is copied before the table is looked at, as the original does
        tCopy.aValue[0] = nRef;
        const Key& nKey = tCopy.aValue[0];
        if (ppBuckets)
        {
            Node** ppLink = FindLink(Bucket(nKey), nKey);
            Node* pNode = *ppLink;
            if (pNode)
            {
                Node* pNext = pNode->pNext;
                pNode->~Node();
                sub_0000000140BB4BD0()->Free(pNode);
                *ppLink = pNext;
                --nSize;
            }
        }
    }
    void EraseAt(Node* pTarget, Node** ppBucket)
    {
        Node** ppLink = ppBucket;
        Node* pNode = *ppLink;
        while (pNode)
        {
            Node* pNext = pNode->pNext;
            if (pNode == pTarget)
            {
                sub_0000000140BB4BD0()->Free(pNode);
                *ppLink = pNext;
                --nSize;
                break;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};

struct Registry_14138B680
{
    char p000[0x20];
    ILock_14138B680* pLock;                 // 0x20
    char p028[0x148];
    Map_14138B680<RecordNode_14138B680, unsigned int> tRecords;   // 0x170
    char p190[0x170];
    Map_14138B680<IdNode_14138B680, unsigned long long> tIds;     // 0x300
};

// 0x000000014138B680
void sub_000000014138B680(Registry_14138B680* pThis, unsigned long long nKey)
{
    LockGuard_14138B680 tGuard(pThis->pLock);
    auto tAt = pThis->tIds.Find(nKey);
    if (tAt.pNode)
    {
        pThis->tRecords.Erase(tAt.pNode->nValue);
        pThis->tIds.EraseAt(tAt.pNode, tAt.ppBucket);
    }
}
