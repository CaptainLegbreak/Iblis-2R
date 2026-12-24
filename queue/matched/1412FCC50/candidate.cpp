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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Record_13A7D40;
void sub_0000000141319000(Record_13A7D40** ppOwner);   // 0x0000000141319000

class ILock_1412FCC50
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct LockGuard_1412FCC50
{
    ILock_1412FCC50* pLock;
    LockGuard_1412FCC50(ILock_1412FCC50* p) : pLock(p) { pLock->Lock(0); }
    ~LockGuard_1412FCC50() { pLock->Unlock(); }
};

inline unsigned long long HashKey_1412FCC50(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xff51afd7ed558ccdULL;
    nKey ^= nKey >> 33;
    nKey *= 0xc4ceb9fe1a85ec53ULL;
    nKey ^= nKey >> 33;
    return nKey;
}

struct IdNode_1412FCC50
{
    IdNode_1412FCC50* pNext;                // 0x00
    unsigned long long nKey;                // 0x08
    unsigned int nValue;                    // 0x10
};
struct RecordNode_1412FCC50
{
    RecordNode_1412FCC50* pNext;            // 0x00
    unsigned int nKey;                      // 0x08
    Record_13A7D40* pValue;                 // 0x10

    ~RecordNode_1412FCC50() { sub_0000000141319000(&pValue); }
};

template <class Node, class Key> struct Map_1412FCC50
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
    Node** Bucket(Key nKey) { return &ppBuckets[HashKey_1412FCC50(nKey) & (nBucketCount - 1)]; }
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
                sub_0000000140B3AC60()->Free(pNode);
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
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nSize;
                break;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};

struct Registry_1412FCC50
{
    char p000[0x20];
    ILock_1412FCC50* pLock;                 // 0x20
    char p028[0x148];
    Map_1412FCC50<RecordNode_1412FCC50, unsigned int> tRecords;   // 0x170
    char p190[0x178];
    Map_1412FCC50<IdNode_1412FCC50, unsigned long long> tIds;     // 0x300
};

// 0x00000001412FCC50
void sub_00000001412FCC50(Registry_1412FCC50* pThis, unsigned long long nKey)
{
    LockGuard_1412FCC50 tGuard(pThis->pLock);
    auto tAt = pThis->tIds.Find(nKey);
    if (tAt.pNode)
    {
        pThis->tRecords.Erase(tAt.pNode->nValue);
        pThis->tIds.EraseAt(tAt.pNode, tAt.ppBucket);
    }
}
