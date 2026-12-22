struct Lock_141388550
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_141388550
{
    Lock_141388550* m_pLock;
    Guard_141388550(Lock_141388550* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~Guard_141388550() { m_pLock->Unlock(); }
};

struct Node_141388550
{
    Node_141388550* pNext;      // 0x00
    void* pValue;               // 0x08
};

// A hash map iterator: the node, its bucket and the end of the buckets.
struct Iterator_141388550
{
    Node_141388550* pNode;
    Node_141388550** ppBucket;
    Node_141388550** ppEnd;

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

struct Map_141388550
{
    char gap00[0xB0];
    unsigned long long nBuckets;    // 0xB0
    Node_141388550** ppBuckets;     // 0xB8
    unsigned long long nSize;       // 0xC0

    Iterator_141388550 Begin()
    {
        Iterator_141388550 it;
        Node_141388550** ppFirst = ppBuckets;
        if (!ppFirst)
        {
            it.pNode = nullptr;
            it.ppEnd = ppBuckets + nBuckets;
            it.ppBucket = it.ppEnd;
            return it;
        }
        it.ppEnd = ppFirst + nBuckets;
        it.pNode = *ppFirst;
        it.ppBucket = ppFirst;
        if (!it.pNode)
        {
            for (Node_141388550** pp = ppFirst + 1; pp < it.ppEnd; ++pp)
            {
                it.ppBucket = pp;
                if ((it.pNode = *pp) != nullptr)
                    break;
            }
        }
        return it;
    }
};

struct Object_141388550
{
    char gap00[8];
    Lock_141388550* pLock;          // 0x08
    Map_141388550* pMap;            // 0x10
};

// Under the lock, returns the value of the map's nIndex-th entry in iteration order (null when out of range).
// 0x0000000141388550
void* sub_0000000141388550(Object_141388550* pObject, unsigned int nIndex)
{
    Guard_141388550 guard(pObject->pLock);
    Map_141388550* pMap = pObject->pMap;
    if (nIndex >= pMap->nSize)
        return nullptr;
    Iterator_141388550 it = pMap->Begin();
    while (nIndex)
    {
        --nIndex;
        it.Next();
    }
    return it.pNode->pValue;
}
