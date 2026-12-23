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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct ICallback_141357BD0
{
    virtual void Destroy(int nFlags);
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct Slot_141357BD0
{
    Tagged14005F1C0 tTagged;

    __forceinline ICallback_141357BD0* Get()
    {
        return tTagged.bHeap ? (ICallback_141357BD0*)(tTagged.nValue & ~1ull) : (ICallback_141357BD0*)this;
    }
    __forceinline ~Slot_141357BD0()
    {
        ICallback_141357BD0* pCallback = Get();
        if (pCallback)
        {
            pCallback->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_141357BD0
{
    Node_141357BD0* pNext;                  // 0x00
    char unk0x08[0x18];
    Slot_141357BD0 tCallback;               // 0x20
};

struct Iterator_141357BD0
{
    Node_141357BD0* pNode;          // 0x00
    Node_141357BD0** ppBucket;      // 0x08
    Node_141357BD0** ppEnd;         // 0x10

    Iterator_141357BD0& operator++()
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
struct Map_141357BD0
{
    unsigned long long nBuckets;    // 0x00
    Node_141357BD0** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_141357BD0 Erase(const Iterator_141357BD0& tWhere);
    Iterator_141357BD0 End()
    {
        Iterator_141357BD0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x0000000141357BD0
Iterator_141357BD0 Map_141357BD0::Erase(const Iterator_141357BD0& tWhere)
{
    Node_141357BD0** ppBucket = tWhere.ppBucket;
    Node_141357BD0** ppLink = ppBucket;
    for (Node_141357BD0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_141357BD0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_141357BD0* pNext = pNode->pNext;
            pNode->~Node_141357BD0();
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
