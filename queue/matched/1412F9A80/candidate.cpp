struct Lock_1412F9A80
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_1412F9A80
{
    Lock_1412F9A80* m_pLock;
    Guard_1412F9A80(Lock_1412F9A80* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~Guard_1412F9A80() { m_pLock->Unlock(); }
};

struct Node_1412F9A80
{
    Node_1412F9A80* pNext;      // 0x00
    void* pValue;               // 0x08
};

// A hash map iterator: the node, its bucket and the end of the buckets.
struct Iterator_1412F9A80
{
    Node_1412F9A80* pNode;
    Node_1412F9A80** ppBucket;
    Node_1412F9A80** ppEnd;

    Iterator_1412F9A80(Node_1412F9A80* p, Node_1412F9A80** ppFirst, Node_1412F9A80** ppLast)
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

struct Map_1412F9A80
{
    char gap00[0xB0];
    unsigned long long nBuckets;    // 0xB0
    Node_1412F9A80** ppBuckets;     // 0xB8
    unsigned long long nSize;       // 0xC0

    Iterator_1412F9A80 End()
    {
        return Iterator_1412F9A80(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets);
    }
    Iterator_1412F9A80 Begin()
    {
        if (ppBuckets)
        {
            Iterator_1412F9A80 it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return End();
    }
};

struct Object_1412F9A80
{
    char gap00[8];
    Lock_1412F9A80* pLock;          // 0x08
    Map_1412F9A80* pMap;            // 0x10
};

// Under the lock, returns the value of the map's nIndex-th entry in iteration order (null when out of range).
// 0x00000001412F9A80
void* sub_00000001412F9A80(Object_1412F9A80* pObject, unsigned int nIndex)
{
    Guard_1412F9A80 guard(pObject->pLock);
    Map_1412F9A80* pMap = pObject->pMap;
    if (nIndex >= pMap->nSize)
        return nullptr;
    Iterator_1412F9A80 it = pMap->Begin();
    while (nIndex)
    {
        --nIndex;
        it.Next();
    }
    return it.pNode->pValue;
}
