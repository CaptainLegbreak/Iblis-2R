// Panel message handler: a "LootFilterProfilePanelMessage" is routed by its id (the message's second word) to the
// callback registered for it in this panel's hash table, if any; every other message goes to the base dispatcher.
struct Widget;
struct WidgetEvent;
extern const char g_0000000141655309[];   // 0x0000000141655309
unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0
void sub_00000001405F7FA0(Widget*, void*);   // 0x00000001405F7FA0

struct ICallable_140C4D380
{
    virtual void Slot0();
    virtual void Invoke(WidgetEvent* pEvent);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_140C4D380
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_140C4D380* Get() { return bOnHeap ? (ICallable_140C4D380*)(nStorage & ~1ull) : (ICallable_140C4D380*)this; }
};

struct Node_140C4D380
{
    Node_140C4D380* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Function_140C4D380 tCallback;           // 0x10
};

struct WidgetEvent
{
    unsigned long long id;                  // 0x00
    unsigned long long nId;                 // 0x08
};

inline unsigned long long Hash_140C4D380(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140C4D380** FindLink_140C4D380(Node_140C4D380** link, unsigned long long key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Iterator_140C4D380
{
    Node_140C4D380* pNode;
    Node_140C4D380** ppBucket;
    Node_140C4D380** ppEnd;
    Iterator_140C4D380(Node_140C4D380* n, Node_140C4D380** b, Node_140C4D380** e) : pNode(n), ppBucket(b), ppEnd(e) {}
    bool operator!=(const Iterator_140C4D380& o) const { return pNode != o.pNode; }
};

struct Map_140C4D380
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C4D380** ppBuckets;             // 0x08

    Iterator_140C4D380 end() { return Iterator_140C4D380(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_140C4D380 find(const unsigned long long& key)
    {
        if (!ppBuckets)
            return end();
        auto bucket = &ppBuckets[Hash_140C4D380(key) & (nBucketCount - 1)];
        auto link = FindLink_140C4D380(bucket, key);
        if (!*link)
            return end();
        return Iterator_140C4D380(*link, bucket, ppBuckets + nBucketCount);
    }
};

struct Panel_140C4D380
{
    char _unk0x00[0x1C0];
    Map_140C4D380 tCallbacks;               // 0x1C0

    void sub_0000000140C4D380(WidgetEvent* pEvent);
};

// 0x0000000140C4D380
void Panel_140C4D380::sub_0000000140C4D380(WidgetEvent* pEvent)
{
    if (pEvent->id == sub_000000014005FAB0(g_0000000141655309, 0xaf64014c86022b6bull))
    {
        auto nId = pEvent->nId;
        auto it = tCallbacks.find(nId);
        if (it != tCallbacks.end())
            it.pNode->tCallback.Get()->Invoke(pEvent);
        return;
    }
    sub_00000001405F7FA0((Widget*)this, pEvent);
}
