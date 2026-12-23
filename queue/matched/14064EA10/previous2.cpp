struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Node_1407BBEB0;
void sub_000000014064F130(Node_1407BBEB0** ppHead, Node_1407BBEB0* pNode);   // 0x000000014064F130

struct Node_140518110
{
    Node_140518110* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Node_1407BBEB0* pEntry;                     // 0x10
};
struct Iterator_140518110
{
    Node_140518110* pNode;                      // 0x00
    Node_140518110** ppBucket;                  // 0x08
    Node_140518110** ppEnd;                     // 0x10
};
struct Map_140518110
{
    unsigned long long nBuckets;                // 0x00
    Node_140518110** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    static unsigned long long Hash(unsigned long long x)
    {
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return x;
    }
    __forceinline static Node_140518110** FindLink(Node_140518110** ppLink, unsigned long long nKey)
    {
        for (Node_140518110* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Iterator_140518110 Find(const unsigned long long& nKey)
    {
        Iterator_140518110 tResult;
        if (!ppBuckets)
        {
            tResult.pNode = nullptr;
            tResult.ppBucket = ppBuckets + nBuckets;
            tResult.ppEnd = ppBuckets + nBuckets;
            return tResult;
        }
        Node_140518110** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        Node_140518110* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        tResult.pNode = pNode;
        tResult.ppBucket = ppBucket;
        tResult.ppEnd = ppBuckets + nBuckets;
        return tResult;
    }
    Iterator_140518110 Erase(Iterator_140518110 tWhere);   // 0x0000000140518110
};

extern _RTL_SRWLOCK g_0000000141A86538;   // 0x0000000141A86538
extern char g_0000000141A86540[];   // 0x0000000141A86540
// iblis: differs the whole map (bucket count, buckets, count); other units name its fields one by one
extern char g_0000000141A86560[];   // 0x0000000141A86560
// iblis: differs the list's head; other units only take its address

// Under the table's lock: finds the entry for *pKey, unlinks its list node and erases it. Returns whether it was there.
// 0x000000014064EA10
bool sub_000000014064EA10(void* pUnused, const unsigned long long* pKey)
{
    (void)pUnused;
    AcquireSRWLockExclusive(&g_0000000141A86538);
    bool bFound;
    Iterator_140518110 tIt = (*(Map_140518110*)g_0000000141A86540).Find(*pKey);
    if (tIt.pNode)
    {
        sub_000000014064F130((Node_1407BBEB0**)g_0000000141A86560, tIt.pNode->pEntry);
        (*(Map_140518110*)g_0000000141A86540).Erase(tIt);
        bFound = true;
    }
    else
        bFound = false;
    ReleaseSRWLockExclusive(&g_0000000141A86538);
    return bFound;
}
