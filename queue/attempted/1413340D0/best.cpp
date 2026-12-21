typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};

// A set node: the next link and its owned key string.
struct Node_1413340D0
{
    Node_1413340D0* pNext;                  // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18  negative: the key uses its own buffer
};

struct Set_1413340D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413340D0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
};

Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// Removes the key from the set; returns how many entries went (0 or 1).
// 0x00000001413340D0
unsigned long long sub_00000001413340D0(Set_1413340D0* pThis, String_140CA9E50 tKey)
{
    Node_1413340D0** ppBuckets = pThis->ppBuckets;
    if (!ppBuckets)
        return 0;
    unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
    unsigned long long nIndex = (pThis->nBucketCount - 1) & nHash;
    Node_1413340D0** ppLink = (Node_1413340D0**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppBuckets[nIndex], &tKey);
    Node_1413340D0* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_1413340D0* pNext = pNode->pNext;
    if (pNode->nCapacity >= 0)
    {
        void* p = pNode->pData;
        sub_0000000140BB4BD0()->Free(p);
    }
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --pThis->nCount;
    return 1;
}
