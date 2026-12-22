struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000141508540_Object;
void sub_0000000141508540(sub_0000000141508540_Object* pObject);   // 0x0000000141508540

struct Node_1414DEFC0
{
    Node_1414DEFC0* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    sub_0000000141508540_Object* pValue;            // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_1414DEFC0
{
    Node_1414DEFC0* pNode;
    Node_1414DEFC0** ppBucket;
    Node_1414DEFC0** ppEnd;
    Iterator_1414DEFC0(Node_1414DEFC0* p, Node_1414DEFC0** a, Node_1414DEFC0** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_1414DEFC0*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1414DEFC0*)0)
            SkipEmpty();
    }
};
struct Map_1414DEFC0
{
    unsigned long long nBucketCount;
    Node_1414DEFC0** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_1414DEFC0 End()
    {
        Node_1414DEFC0** ppEnd = ppBuckets + nBucketCount;
        return Iterator_1414DEFC0(nullptr, ppEnd, ppEnd);
    }
    Iterator_1414DEFC0 Begin()
    {
        Node_1414DEFC0** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_1414DEFC0 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_1414DEFC0(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_1414DEFC0(Iterator_1414DEFC0 it, Iterator_1414DEFC0 e, F f)
{
    for (; it.pNode > e.pNode; it.Next())
        f(it.pNode->pValue);
}

struct Object_1414DEFC0
{
    char pad0x000[0x640];
    Map_1414DEFC0 tEntries;                         // 0x640
    _RTL_SRWLOCK tLock;                             // 0x660
    char pad0x668[0x690 - 0x668];
    bool b690;                                      // 0x690

    void sub_00000001414DEFC0();
};

// Raises the object's flag, then every entry's, under the lock.
// 0x00000001414DEFC0
void Object_1414DEFC0::sub_00000001414DEFC0()
{
    b690 = true;
    AcquireSRWLockExclusive(&tLock);
    Each_1414DEFC0(tEntries.Begin(), tEntries.End(), sub_0000000141508540);
    ReleaseSRWLockExclusive(&tLock);
}
