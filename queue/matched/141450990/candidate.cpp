struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000141479F00_Object;
void sub_0000000141479F00(sub_0000000141479F00_Object* pObject);   // 0x0000000141479F00

struct Node_141450990
{
    Node_141450990* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    sub_0000000141479F00_Object* pValue;            // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_141450990
{
    Node_141450990* pNode;
    Node_141450990** ppBucket;
    Node_141450990** ppEnd;
    Iterator_141450990(Node_141450990* p, Node_141450990** a, Node_141450990** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_141450990*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_141450990*)0)
            SkipEmpty();
    }
};
struct Map_141450990
{
    unsigned long long nBucketCount;
    Node_141450990** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_141450990 End()
    {
        Node_141450990** ppEnd = ppBuckets + nBucketCount;
        return Iterator_141450990(nullptr, ppEnd, ppEnd);
    }
    Iterator_141450990 Begin()
    {
        Node_141450990** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_141450990 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_141450990(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_141450990(Iterator_141450990 it, Iterator_141450990 e, F f)
{
    for (; it.pNode > e.pNode; it.Next())
        f(it.pNode->pValue);
}

struct Object_141450990
{
    char pad0x000[0x640];
    Map_141450990 tEntries;                         // 0x640
    _RTL_SRWLOCK tLock;                             // 0x660
    char pad0x668[0x690 - 0x668];
    bool b690;                                      // 0x690

    void sub_0000000141450990();
};

// Raises the object's flag, then every entry's, under the lock.
// 0x0000000141450990
void Object_141450990::sub_0000000141450990()
{
    b690 = true;
    AcquireSRWLockExclusive(&tLock);
    Each_141450990(tEntries.Begin(), tEntries.End(), sub_0000000141479F00);
    ReleaseSRWLockExclusive(&tLock);
}
