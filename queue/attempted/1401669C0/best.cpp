// A listener notified with the event (slot 1).
struct IListener_1401669C0
{
    virtual void Slot0();
    virtual void Notify(void* pEvent);
};

struct Node_1401669C0
{
    Node_1401669C0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    IListener_1401669C0* pListener;         // 0x10
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1401669C0
{
    Node_1401669C0* pNode;
    Node_1401669C0** ppBucket;
    Node_1401669C0** ppEnd;

    Iterator_1401669C0& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

struct Dispatcher_1401669C0
{
    void* pVtbl;                            // 0x00
    unsigned long long nBuckets;            // 0x08
    Node_1401669C0** ppBuckets;             // 0x10
    unsigned long long nCount;              // 0x18
    char pad20[8];
    bool bMuted;                            // 0x28
};

// Passes the event to every listener in the map unless the dispatcher is muted.
// 0x00000001401669C0
void sub_00000001401669C0(Dispatcher_1401669C0* pThis, void* pEvent)
{
    if (pThis->bMuted)
        return;
    if (!pThis->ppBuckets)
        return;
    Iterator_1401669C0 it;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    it.pNode = *it.ppBucket;
    if (!it.pNode)
        ++it;
    while (it.pNode)
    {
        it.pNode->pListener->Notify(pEvent);
        ++it;
    }
}
