#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Error_1412CAA80
{
    int nKind;                                  // 0x00
    int nCode;                                  // 0x04
};

extern const void* g_0000000141C38298;          // 0x0000000141C38298

// The object the tagged slot holds, inline or on the heap.
struct Held_1412CC6E0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Error_1412CAA80* pError, const void* pReply);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_1412CC6E0
{
    Tagged14005F1C0 tTagged;                    // 0x00

    Held_1412CC6E0* Get() { return tTagged.bHeap ? (Held_1412CC6E0*)(tTagged.nValue & ~1ull) : (Held_1412CC6E0*)&tTagged; }
    void operator()(Error_1412CAA80 tError, const void* pReply) { Get()->Invoke(&tError, pReply); }
};

// A hash node: the chain link, then the entry.
struct Node_1412CC6E0
{
    Node_1412CC6E0* pNext;                      // 0x00
    char aKey08[0x18];                          // 0x08
    Function_1412CC6E0 tFunction20;             // 0x20
};

struct Map_1412CC6E0;
void sub_00000001412CC6E0(Map_1412CC6E0* pMap);   // 0x00000001412CC6E0

// Walks every node of a map (the iterator of the verified 0x140153C70).
struct Iterator_1412CAA80
{
    Node_1412CC6E0* pNode;
    Node_1412CC6E0** ppBucket;
    Node_1412CC6E0** ppEnd;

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
        if (pNode > (Node_1412CC6E0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

// A chained hash table: its bucket count and bucket array.
struct Map_1412CC6E0
{
    unsigned long long nBuckets;                // 0x00
    Node_1412CC6E0** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10
    float fMaxLoad;                             // 0x18

    Map_1412CC6E0(Map_1412CC6E0&& tOther)
        : nBuckets(std::exchange(tOther.nBuckets, 8)), ppBuckets(std::exchange(tOther.ppBuckets, nullptr)), nCount(std::exchange(tOther.nCount, 0)), fMaxLoad(std::exchange(tOther.fMaxLoad, 1.0f))
    {
    }
    ~Map_1412CC6E0() { sub_00000001412CC6E0(this); }
};

// A map whose nodes hold nothing to destroy.
struct Node_1412CAA80
{
    Node_1412CAA80* pNext;                      // 0x00
};

struct PlainMap_1412CAA80
{
    unsigned long long nBuckets;                // 0x00
    Node_1412CAA80** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10
    float fMaxLoad;                             // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                for (Node_1412CAA80* pNode = ppBuckets[i]; pNode; )
                {
                    Node_1412CAA80* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

struct Client_1412CAA80
{
    char pad00[0x90];
    PlainMap_1412CAA80 tStreams;                // 0x90
    Map_1412CC6E0 tPending;                     // 0xB0
};

// Fails every pending request with error 10 of kind 6 and an empty reply, then forgets the requests and the streams.
// 0x00000001412CAA80
void sub_00000001412CAA80(Client_1412CAA80* pClient)
{
    Map_1412CC6E0 tPending(static_cast<Map_1412CC6E0&&>(pClient->tPending));
    if (tPending.ppBuckets)
    {
        Iterator_1412CAA80 it;
        it.pNode = *tPending.ppBuckets;
        it.ppBucket = tPending.ppBuckets;
        it.ppEnd = tPending.ppBuckets + tPending.nBuckets;
        if (it.pNode <= (Node_1412CC6E0*)0)
            it.SkipEmpty();
        for (; it.pNode; it.Next())
        {
            if (it.pNode->tFunction20.Get())
            {
                Error_1412CAA80 tError = { 6, 10 };
                it.pNode->tFunction20(tError, &g_0000000141C38298);
            }
        }
    }
    pClient->tStreams.Clear();
}
