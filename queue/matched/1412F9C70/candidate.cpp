struct Lock_1412F9C70
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_1412F9C70
{
    Lock_1412F9C70* m_pLock;
    Guard_1412F9C70(Lock_1412F9C70* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~Guard_1412F9C70() { m_pLock->Unlock(); }
};

struct Node_1412F9C70
{
    Node_1412F9C70* pNext;      // 0x00
    char aKey[0x28];            // 0x08
    void* pValue;               // 0x30
};

// A hash map iterator: the node, its bucket and the end of the buckets.
struct Iterator_1412F9C70
{
    Node_1412F9C70* pNode;
    Node_1412F9C70** ppBucket;
    Node_1412F9C70** ppEnd;

    Iterator_1412F9C70(Node_1412F9C70* p, Node_1412F9C70** ppFirst, Node_1412F9C70** ppLast)
        : pNode(p), ppBucket(ppFirst), ppEnd(ppLast)
    {
    }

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
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_1412F9C70
{
    char gap00[0xB0];
    unsigned long long nBuckets;    // 0xB0
    Node_1412F9C70** ppBuckets;     // 0xB8
    unsigned long long nSize;       // 0xC0

    Iterator_1412F9C70 End()
    {
        return Iterator_1412F9C70(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets);
    }
    Iterator_1412F9C70 Begin()
    {
        if (ppBuckets)
        {
            Iterator_1412F9C70 it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return End();
    }
};

struct Object_1412F9C70
{
    char gap00[8];
    Lock_1412F9C70* pLock;          // 0x08
    Map_1412F9C70* pMap;            // 0x30
};

// Under the lock, returns the value of the map's nIndex-th entry in iteration order (null when out of range).
// 0x00000001412F9C70
void* sub_00000001412F9C70(Object_1412F9C70* pObject, unsigned int nIndex)
{
    Guard_1412F9C70 guard(pObject->pLock);
    Map_1412F9C70* pMap = pObject->pMap;
    if (nIndex >= pMap->nSize)
        return nullptr;
    Iterator_1412F9C70 it = pMap->Begin();
    while (nIndex)
    {
        --nIndex;
        it.Next();
    }
    return it.pNode->pValue;
}
