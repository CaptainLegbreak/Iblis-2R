typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};

// A map node: the next link, its owned key string and the value.
struct Node_1413193D0
{
    Node_1413193D0* pNext;                  // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18  negative: the key uses its own buffer
    char aBuffer[0x10];                     // 0x20
    char aValue[1];                         // 0x30: an object with a destructor of its own
};

struct Map_1413193D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413193D0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
};

struct Object_141316B60;
void sub_0000000141316B60(Object_141316B60* pThis);   // 0x0000000141316B60
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// Removes the key and its value from the map; returns how many entries went (0 or 1).
// 0x00000001413193D0
unsigned long long sub_00000001413193D0(Map_1413193D0* pThis, String_140C2E2D0 tKey)
{
    Node_1413193D0** ppBuckets = pThis->ppBuckets;
    if (!ppBuckets)
        return 0;
    unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
    unsigned long long nIndex = (pThis->nBucketCount - 1) & nHash;
    Node_1413193D0** ppLink = (Node_1413193D0**)sub_0000000140064A60(nHash, (Node_140C2E2D0**)&ppBuckets[nIndex], &tKey);
    Node_1413193D0* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_1413193D0* pNext = pNode->pNext;
    sub_0000000141316B60((Object_141316B60*)pNode->aValue);
    if (pNode->nCapacity >= 0)
    {
        void* p = pNode->pData;
        sub_0000000140B3AC60()->Free(p);
    }
    sub_0000000140B3AC60()->Free(pNode);
    *ppLink = pNext;
    --pThis->nCount;
    return 1;
}
