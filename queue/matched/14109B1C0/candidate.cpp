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

struct Argument_14109B1C0;   // passed through to the listeners
struct IListener_14109B1C0
{
    virtual void Slot0();
    virtual void Invoke(Argument_14109B1C0& tA, Argument_14109B1C0& tB, Argument_14109B1C0& tC, Argument_14109B1C0& tD);   // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Listener_14109B1C0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    IListener_14109B1C0* Get() { return bHeap ? (IListener_14109B1C0*)(nWord & ~1ull) : (IListener_14109B1C0*)this; }
    void operator()(Argument_14109B1C0& tA, Argument_14109B1C0& tB, Argument_14109B1C0& tC, Argument_14109B1C0& tD) { Get()->Invoke(tA, tB, tC, tD); }
};

struct Node_14109B1C0
{
    Node_14109B1C0* pNext;                  // 0x00
    int nKey;                               // 0x08
    Listener_14109B1C0 tListener;           // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_14109B1C0
{
    Node_14109B1C0* pNode;
    Node_14109B1C0** ppBucket;
    Node_14109B1C0** ppEnd;

    Iterator_14109B1C0(Node_14109B1C0* p, Node_14109B1C0** ppFirst, Node_14109B1C0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_14109B1C0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_14109B1C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14109B1C0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_14109B1C0 First()
    {
        Iterator_14109B1C0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Node_14109B1C0** Bucket(int nKey)
    {
        unsigned long long n = (unsigned int)nKey * 0xFF51AFD7ED558CCDull;
        n = (n ^ (n >> 33)) * 0xC4CEB9FE1A85EC53ull;
        return &ppBuckets[(n ^ (n >> 33)) & (nBucketCount - 1)];
    }
    Node_14109B1C0* Find(int nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_14109B1C0** ppLink = Bucket(nKey);
        Node_14109B1C0* pNode = *ppLink;
        while (pNode && nKey != pNode->nKey)
        {
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        }
        return *ppLink;
    }

    Iterator_14109B1C0 End() { return Iterator_14109B1C0(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_14109B1C0 Begin()
    {
        if (ppBuckets)
            return First();
        return End();
    }
};

// The engine's critical section and its scoped lock.
struct Section_14109B1C0
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};

struct Lock_14109B1C0
{
    Section_14109B1C0* pSection;
    Lock_14109B1C0(Section_14109B1C0& t) : pSection(&t) { t.Enter(); }
    ~Lock_14109B1C0() { pSection->Leave(); }
};

struct Event_14109B1C0
{
    char pad00[8];
    Map_14109B1C0 tListeners;               // 0x08
    char pad20[0x28 - 0x20];
    Section_14109B1C0 tSection;             // 0x28

    GrowArray_1400D6190 Collect()
    {
        Lock_14109B1C0 tLock(tSection);
        GrowArray_1400D6190 tKeys;
        tKeys.Reserve(tListeners.nSize);
        for (Iterator_14109B1C0 it = tListeners.Begin(); it.pNode; it.Next())
            tKeys.Add(it.pNode->nKey);
        return tKeys;
    }
    void Broadcast(Argument_14109B1C0& tA, Argument_14109B1C0& tB, Argument_14109B1C0& tC, Argument_14109B1C0& tD);
};

// Collects the listeners' ids under the lock, then calls each one that is still there.
// 0x000000014109B1C0
void Event_14109B1C0::Broadcast(Argument_14109B1C0& tA, Argument_14109B1C0& tB, Argument_14109B1C0& tC, Argument_14109B1C0& tD)
{
    GrowArray_1400D6190 tKeys = Collect();
    for (int nKey : tKeys)
    {
        Lock_14109B1C0 tLock(tSection);
        Node_14109B1C0* pNode = tListeners.Find(nKey);
        if (pNode)
            pNode->tListener(tA, tB, tC, tD);
    }
}
