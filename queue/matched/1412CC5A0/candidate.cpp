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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct ICallback_1412CC5A0
{
    virtual void Destroy(int nFlags);
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct Slot_1412CC5A0
{
    Tagged14005F1C0 tTagged;

    __forceinline ICallback_1412CC5A0* Get()
    {
        return tTagged.bHeap ? (ICallback_1412CC5A0*)(tTagged.nValue & ~1ull) : (ICallback_1412CC5A0*)this;
    }
    __forceinline ~Slot_1412CC5A0()
    {
        ICallback_1412CC5A0* pCallback = Get();
        if (pCallback)
        {
            pCallback->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1412CC5A0
{
    Node_1412CC5A0* pNext;                  // 0x00
    char unk0x08[0x18];
    Slot_1412CC5A0 tCallback;               // 0x20
};

struct Iterator_1412CC5A0
{
    Node_1412CC5A0* pNode;          // 0x00
    Node_1412CC5A0** ppBucket;      // 0x08
    Node_1412CC5A0** ppEnd;         // 0x10

    Iterator_1412CC5A0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
        return *this;
    }
};

// A chained hash table: its bucket count, bucket array and element count.
struct Map_1412CC5A0
{
    unsigned long long nBuckets;    // 0x00
    Node_1412CC5A0** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_1412CC5A0 Erase(const Iterator_1412CC5A0& tWhere);
    Iterator_1412CC5A0 End()
    {
        Iterator_1412CC5A0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x00000001412CC5A0
Iterator_1412CC5A0 Map_1412CC5A0::Erase(const Iterator_1412CC5A0& tWhere)
{
    Node_1412CC5A0** ppBucket = tWhere.ppBucket;
    Node_1412CC5A0** ppLink = ppBucket;
    for (Node_1412CC5A0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1412CC5A0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_1412CC5A0* pNext = pNode->pNext;
            pNode->~Node_1412CC5A0();
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
