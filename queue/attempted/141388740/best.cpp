struct Lock_141388740
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_141388740
{
    Lock_141388740* m_pLock;
    Guard_141388740(Lock_141388740* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~Guard_141388740() { m_pLock->Unlock(); }
};

struct Node_141388740
{
    Node_141388740* pNext;      // 0x00
    void* p08;                  // 0x08
    void* pValue;               // 0x10
};

// A hash map iterator: the node, its bucket and the end of the buckets.
struct Iterator_141388740
{
    Node_141388740* pNode;
    Node_141388740** ppBucket;
    Node_141388740** ppEnd;

    void Next()
    {
        if (pNode && (pNode = pNode->pNext) != nullptr)
            return;
        while (++ppBucket < ppEnd)
        {
            if ((pNode = *ppBucket) != nullptr)
                return;
        }
    }
};

struct Map_141388740
{
    char gap00[0xB0];
    unsigned long long nBuckets;    // 0xB0
    Node_141388740** ppBuckets;     // 0xB8
    unsigned long long nSize;       // 0xC0

    Iterator_141388740 Begin()
    {
        Iterator_141388740 it;
        if (Node_141388740** ppFirst = ppBuckets)
        {
            Node_141388740** ppEnd = ppFirst + nBuckets;
            Node_141388740* pNode = *ppFirst;
            Node_141388740** ppBucket = ppFirst;
            if (!pNode)
            {
                while (++ppBucket < ppEnd)
                {
                    if ((pNode = *ppBucket) != nullptr)
                        break;
                }
            }
            it.pNode = pNode;
            it.ppBucket = ppBucket;
            it.ppEnd = ppEnd;
        }
        else
        {
            it.pNode = nullptr;
            it.ppBucket = ppBuckets + nBuckets;
            it.ppEnd = it.ppBucket;
        }
        return it;
    }
};

struct Object_141388740
{
    char gap00[8];
    Lock_141388740* pLock;          // 0x08
    Map_141388740* pMap;            // 0x10
};

// Under the lock, returns the value of the map's nIndex-th entry in iteration order (null when out of range).
// 0x0000000141388740
void* sub_0000000141388740(Object_141388740* pObject, unsigned int nIndex)
{
    Guard_141388740 guard(pObject->pLock);
    Map_141388740* pMap = pObject->pMap;
    if (nIndex >= pMap->nSize)
        return nullptr;
    Iterator_141388740 it = pMap->Begin();
    while (nIndex)
    {
        --nIndex;
        it.Next();
    }
    return it.pNode->pValue;
}
