#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Error_141356120
{
    int nKind;                                  // 0x00
    int nCode;                                  // 0x04
};

extern const void* g_0000000141D274B8;          // 0x0000000141D274B8

// The object the tagged slot holds, inline or on the heap.
struct Held_141351D90
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Error_141356120* pError, const void* pReply);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_141351D90
{
    Tagged14005F1C0 tTagged;                    // 0x00

    Held_141351D90* Get() { return tTagged.bHeap ? (Held_141351D90*)(tTagged.nValue & ~1ull) : (Held_141351D90*)&tTagged; }
    void operator()(Error_141356120 tError, const void* pReply) { Get()->Invoke(&tError, pReply); }
};

// A hash node: the chain link, then the entry.
struct Node_141351D90
{
    Node_141351D90* pNext;                      // 0x00
    char aKey08[0x18];                          // 0x08
    Function_141351D90 tFunction20;             // 0x20
};

struct Map_141351D90;
void sub_0000000141351D90(Map_141351D90* pMap);   // 0x0000000141351D90

// Walks every node of a map (the iterator of the verified 0x140188480).
struct Iterator_141356120
{
    Node_141351D90* pNode;
    Node_141351D90** ppBucket;
    Node_141351D90** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    void Next()
    {
        if (pNode > (Node_141351D90*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

// A chained hash table: its bucket count and bucket array.
struct Map_141351D90
{
    unsigned long long nBuckets;                // 0x00
    Node_141351D90** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10
    float fMaxLoad;                             // 0x18

    Map_141351D90(Map_141351D90&& tOther)
        : nBuckets(std::exchange(tOther.nBuckets, 8)), ppBuckets(std::exchange(tOther.ppBuckets, nullptr)), nCount(std::exchange(tOther.nCount, 0)), fMaxLoad(std::exchange(tOther.fMaxLoad, 1.0f))
    {
    }
    ~Map_141351D90() { sub_0000000141351D90(this); }
};

// A map whose nodes hold nothing to destroy.
struct Node_141356120
{
    Node_141356120* pNext;                      // 0x00
};

struct PlainMap_141356120
{
    unsigned long long nBuckets;                // 0x00
    Node_141356120** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10
    float fMaxLoad;                             // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                for (Node_141356120* pNode = ppBuckets[i]; pNode; )
                {
                    Node_141356120* pNext = pNode->pNext;
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

struct Client_141356120
{
    char pad00[0x90];
    PlainMap_141356120 tStreams;                // 0x90
    Map_141351D90 tPending;                     // 0xB0
};

// Fails every pending request with error 10 of kind 6 and an empty reply, then forgets the requests and the streams.
// 0x0000000141356120
void sub_0000000141356120(Client_141356120* pClient)
{
    Map_141351D90 tPending(static_cast<Map_141351D90&&>(pClient->tPending));
    if (tPending.ppBuckets)
    {
        Iterator_141356120 it;
        it.pNode = *tPending.ppBuckets;
        it.ppBucket = tPending.ppBuckets;
        it.ppEnd = tPending.ppBuckets + tPending.nBuckets;
        if (it.pNode <= (Node_141351D90*)0)
            it.SkipEmpty();
        for (; it.pNode; it.Next())
        {
            if (it.pNode->tFunction20.Get())
            {
                Error_141356120 tError = { 6, 10 };
                it.pNode->tFunction20(tError, &g_0000000141D274B8);
            }
        }
    }
    pClient->tStreams.Clear();
}
