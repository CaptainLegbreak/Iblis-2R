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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// LTCG saw that these three only write through their arguments.
struct GrowArray_1400EDA80;
struct IntArray_00000001402675C0;
__declspec(noalias) void* sub_00000001400EDA80(GrowArray_1400EDA80* pArray, unsigned long long nMinimum);   // 0x00000001400EDA80
__declspec(noalias) void sub_00000001402675C0(IntArray_00000001402675C0* pArray, int* pDest);   // 0x00000001402675C0
__declspec(noalias) void sub_000000014036D870(GrowArray_1400EDA80* pArray, const int& nKey);   // 0x000000014036D870

// A growable array of listener ids; the top bit of the capacity marks storage it does not own.
struct GrowArray_1400EDA80
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    GrowArray_1400EDA80() : pData(nullptr), nCount(0), nCapacity(0), bBorrowed(0) {}
    ~GrowArray_1400EDA80()
    {
        if (!bBorrowed)
            sub_0000000140BB4BD0()->Free(pData);
    }
    void Reserve(unsigned long long nMinimum)
    {
        if (nMinimum > nCapacity)
        {
            int* pNew = (int*)sub_00000001400EDA80(this, nMinimum);
            sub_00000001402675C0((IntArray_00000001402675C0*)this, pNew);
            pData = pNew;
            bBorrowed = 0;
        }
    }
    int* begin() { return pData; }
    int* end() { return pData + nCount; }
    void Add(const int& nKey) { sub_000000014036D870(this, nKey); }
};

struct Argument_14110BD90;   // passed through to the listeners
struct IListener_14110BD90
{
    virtual void Slot0();
    virtual void Invoke(Argument_14110BD90& tA, const int& nB);   // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Listener_14110BD90
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    IListener_14110BD90* Get() { return bHeap ? (IListener_14110BD90*)(nWord & ~1ull) : (IListener_14110BD90*)this; }
    void operator()(Argument_14110BD90& tA, int nB) { Get()->Invoke(tA, nB); }
};

struct Node_14110BD90
{
    Node_14110BD90* pNext;                  // 0x00
    int nKey;                               // 0x08
    Listener_14110BD90 tListener;           // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_14110BD90
{
    Node_14110BD90* pNode;
    Node_14110BD90** ppBucket;
    Node_14110BD90** ppEnd;

    Iterator_14110BD90(Node_14110BD90* p, Node_14110BD90** ppFirst, Node_14110BD90** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_14110BD90*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_14110BD90
{
    unsigned long long nBucketCount;        // 0x00
    Node_14110BD90** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_14110BD90 First()
    {
        Iterator_14110BD90 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Node_14110BD90** Bucket(int nKey)
    {
        unsigned long long n = (unsigned int)nKey * 0xFF51AFD7ED558CCDull;
        n = (n ^ (n >> 33)) * 0xC4CEB9FE1A85EC53ull;
        return &ppBuckets[(n ^ (n >> 33)) & (nBucketCount - 1)];
    }
    Node_14110BD90* Find(int nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_14110BD90** ppLink = Bucket(nKey);
        Node_14110BD90* pNode = *ppLink;
        while (pNode && nKey != pNode->nKey)
        {
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        }
        return *ppLink;
    }

    Iterator_14110BD90 End() { return Iterator_14110BD90(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_14110BD90 Begin()
    {
        if (ppBuckets)
            return First();
        return End();
    }
};

// The engine's critical section and its scoped lock.
struct Section_14110BD90
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};

struct Lock_14110BD90
{
    Section_14110BD90* pSection;
    Lock_14110BD90(Section_14110BD90& t) : pSection(&t) { t.Enter(); }
    ~Lock_14110BD90() { pSection->Leave(); }
};

struct Event_14110BD90
{
    char pad00[8];
    Map_14110BD90 tListeners;               // 0x08
    char pad20[0x28 - 0x20];
    Section_14110BD90 tSection;             // 0x28

    GrowArray_1400EDA80 Collect()
    {
        Lock_14110BD90 tLock(tSection);
        GrowArray_1400EDA80 tKeys;
        tKeys.Reserve(tListeners.nSize);
        for (Iterator_14110BD90 it = tListeners.Begin(); it.pNode; it.Next())
            tKeys.Add(it.pNode->nKey);
        return tKeys;
    }
    void Broadcast(Argument_14110BD90& tA, int nB);
};

// Collects the listeners' ids under the lock, then calls each one that is still there.
// 0x000000014110BD90
void Event_14110BD90::Broadcast(Argument_14110BD90& tA, int nB)
{
    GrowArray_1400EDA80 tKeys = Collect();
    for (int nKey : tKeys)
    {
        Lock_14110BD90 tLock(tSection);
        Node_14110BD90* pNode = tListeners.Find(nKey);
        if (pNode)
            pNode->tListener(tA, nB);
    }
}
