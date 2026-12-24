struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Node_14074C090;
void sub_00000001405DF810(Node_14074C090** ppHead, Node_14074C090* pNode);   // 0x00000001405DF810

struct Node_1404A9D50
{
    Node_1404A9D50* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Node_14074C090* pEntry;                     // 0x10
};
struct Iterator_1404A9D50
{
    Node_1404A9D50* pNode;                      // 0x00
    Node_1404A9D50** ppBucket;                  // 0x08
    Node_1404A9D50** ppEnd;                     // 0x10
};
struct Map_1404A9D50
{
    unsigned long long nBuckets;                // 0x00
    Node_1404A9D50** ppBuckets;                 // 0x08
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
    __forceinline static Node_1404A9D50** FindLink(Node_1404A9D50** ppLink, unsigned long long nKey)
    {
        for (Node_1404A9D50* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Iterator_1404A9D50 Find(const unsigned long long& nKey)
    {
        Iterator_1404A9D50 tResult;
        if (!ppBuckets)
        {
            tResult.pNode = nullptr;
            tResult.ppBucket = ppBuckets + nBuckets;
            tResult.ppEnd = ppBuckets + nBuckets;
            return tResult;
        }
        Node_1404A9D50** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        Node_1404A9D50* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        tResult.pNode = pNode;
        tResult.ppBucket = ppBucket;
        tResult.ppEnd = ppBuckets + nBuckets;
        return tResult;
    }
    Iterator_1404A9D50 Erase(Iterator_1404A9D50 tWhere);   // 0x00000001404A9D50
};

extern _RTL_SRWLOCK g_0000000141997338;   // 0x0000000141997338
extern char g_0000000141997340[];   // 0x0000000141997340
// iblis: differs the whole map (bucket count, buckets, count); other units name its fields one by one
struct List_1405DF770;
extern List_1405DF770 g_0000000141997360;   // 0x0000000141997360

// Under the table's lock: finds the entry for *pKey, unlinks its list node and erases it. Returns whether it was there.
// 0x00000001405DF0F0
bool sub_00000001405DF0F0(void* pUnused, const unsigned long long* pKey)
{
    (void)pUnused;
    AcquireSRWLockExclusive(&g_0000000141997338);
    bool bFound;
    Iterator_1404A9D50 tIt = (*(Map_1404A9D50*)g_0000000141997340).Find(*pKey);
    if (tIt.pNode)
    {
        sub_00000001405DF810((Node_14074C090**)((char*)&g_0000000141997360), tIt.pNode->pEntry);
        (*(Map_1404A9D50*)g_0000000141997340).Erase(tIt);
        bFound = true;
    }
    else
        bFound = false;
    ReleaseSRWLockExclusive(&g_0000000141997338);
    return bFound;
}
