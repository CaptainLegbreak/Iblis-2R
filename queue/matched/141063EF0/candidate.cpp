extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// LTCG saw that these three only write through their arguments.
struct GrowArray_1400D6190;
struct IntArray_00000001402206E0;
__declspec(noalias) void* sub_00000001400D6190(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D6190
__declspec(noalias) void sub_00000001402206E0(IntArray_00000001402206E0* pArray, int* pDest);   // 0x00000001402206E0
__declspec(noalias) void sub_0000000140322420(GrowArray_1400D6190* pArray, const int& nKey);   // 0x0000000140322420

// A growable array of listener ids; the top bit of the capacity marks storage it does not own.
struct GrowArray_1400D6190
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    GrowArray_1400D6190() : pData(nullptr), nCount(0), nCapacity(0), bBorrowed(0) {}
    ~GrowArray_1400D6190()
    {
        if (!bBorrowed)
            sub_0000000140B3AC60()->Free(pData);
    }
    void Reserve(unsigned long long nMinimum)
    {
        if (nMinimum > nCapacity)
        {
            int* pNew = (int*)sub_00000001400D6190(this, nMinimum);
            sub_00000001402206E0((IntArray_00000001402206E0*)this, pNew);
            pData = pNew;
            bBorrowed = 0;
        }
    }
    int* begin() { return pData; }
    int* end() { return pData + nCount; }
    void Add(const int& nKey) { sub_0000000140322420(this, nKey); }
};

struct IListener_141063EF0
{
    virtual void Slot0();
    virtual void Invoke();   // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Listener_141063EF0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    IListener_141063EF0* Get() { return bHeap ? (IListener_141063EF0*)(nWord & ~1ull) : (IListener_141063EF0*)this; }
    void operator()() { Get()->Invoke(); }
};

struct Node_141063EF0
{
    Node_141063EF0* pNext;                  // 0x00
    int nKey;                               // 0x08
    Listener_141063EF0 tListener;           // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_141063EF0
{
    Node_141063EF0* pNode;
    Node_141063EF0** ppBucket;
    Node_141063EF0** ppEnd;

    Iterator_141063EF0(Node_141063EF0* p, Node_141063EF0** ppFirst, Node_141063EF0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode > (Node_141063EF0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_141063EF0
{
    unsigned long long nBucketCount;        // 0x00
    Node_141063EF0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_141063EF0 First()
    {
        Iterator_141063EF0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Node_141063EF0** Bucket(int nKey)
    {
        unsigned long long n = (unsigned int)nKey * 0xFF51AFD7ED558CCDull;
        n = (n ^ (n >> 33)) * 0xC4CEB9FE1A85EC53ull;
        return &ppBuckets[(n ^ (n >> 33)) & (nBucketCount - 1)];
    }
    Node_141063EF0* Find(int nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_141063EF0** ppLink = Bucket(nKey);
        Node_141063EF0* pNode = *ppLink;
        while (pNode && nKey != pNode->nKey)
        {
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        }
        return *ppLink;
    }

    Iterator_141063EF0 End() { return Iterator_141063EF0(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_141063EF0 Begin()
    {
        if (ppBuckets)
            return First();
        return End();
    }
};

// The engine's critical section and its scoped lock.
struct Section_141063EF0
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};

struct Lock_141063EF0
{
    Section_141063EF0* pSection;
    Lock_141063EF0(Section_141063EF0& t) : pSection(&t) { t.Enter(); }
    ~Lock_141063EF0() { pSection->Leave(); }
};

struct Event_141063EF0
{
    char pad00[8];
    Map_141063EF0 tListeners;               // 0x08
    char pad20[0x28 - 0x20];
    Section_141063EF0 tSection;             // 0x28

    GrowArray_1400D6190 Collect()
    {
        Lock_141063EF0 tLock(tSection);
        GrowArray_1400D6190 tKeys;
        tKeys.Reserve(tListeners.nSize);
        for (Iterator_141063EF0 it = tListeners.Begin(); it.pNode; it.Next())
            tKeys.Add(it.pNode->nKey);
        return tKeys;
    }
    void Broadcast();
};

// Collects the listeners' ids under the lock, then calls each one that is still there.
// 0x0000000141063EF0
void Event_141063EF0::Broadcast()
{
    GrowArray_1400D6190 tKeys = Collect();
    for (int nKey : tKeys)
    {
        Lock_141063EF0 tLock(tSection);
        Node_141063EF0* pNode = tListeners.Find(nKey);
        if (pNode)
            pNode->tListener();
    }
}
