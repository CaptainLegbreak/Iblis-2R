// A listener notified with the event (slot 1).
struct IListener_1401384E0
{
    virtual void Slot0();
    virtual void Notify(void* pEvent);
};

struct Node_1401384E0
{
    Node_1401384E0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    IListener_1401384E0* pListener;         // 0x10
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1401384E0
{
    Node_1401384E0* pNode;
    Node_1401384E0** ppBucket;
    Node_1401384E0** ppEnd;

    Iterator_1401384E0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (pNode)
            return *this;
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

// The event, handed over as one pointer by value.
struct EventRef_1401384E0
{
    void* p;                                // 0x00
};

struct Dispatcher_1401384E0
{
    void* pVtbl;                            // 0x00
    unsigned long long nBuckets;            // 0x08
    Node_1401384E0** ppBuckets;             // 0x10
    unsigned long long nCount;              // 0x18
    char pad20[8];
    bool bMuted;                            // 0x28
};

// The first listener's place, or the end.
inline Iterator_1401384E0 Begin(Dispatcher_1401384E0* p)
{
    Iterator_1401384E0 it;
    it.ppBucket = p->ppBuckets;
    it.ppEnd = p->ppBuckets + p->nBuckets;
    it.pNode = *it.ppBucket;
    if (!it.pNode)
        ++it;
    return it;
}

// Passes the event to every listener in the map unless the dispatcher is muted.
// 0x00000001401384E0
void sub_00000001401384E0(Dispatcher_1401384E0* pThis, EventRef_1401384E0 tEvent)
{
    void* const pEvent = tEvent.p;
    if (pThis->bMuted)
        return;
    if (!pThis->ppBuckets)
        return;
    const Iterator_1401384E0 tBegin = Begin(pThis);
    Iterator_1401384E0 it = tBegin;
    for (; it.pNode; ++it)
        it.pNode->pListener->Notify(pEvent);
}
