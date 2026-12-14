struct IAllocator_415AEB00;
typedef void* (*AllocFn_140085D60)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140085D60
{
    void* pSlot0;
    AllocFn_140085D60 pfnAlloc;   // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140085D60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Key_140085D60
{
    const char* pText;          // 0x00
    unsigned long long nLength; // 0x08
};

struct Value_140085D60
{
    void* p0;                   // 0x00
    void* p8;                   // 0x08
};

struct Node_140085D60
{
    Node_140085D60* pNext;      // 0x00
    Key_140085D60 tKey;         // 0x08
    Value_140085D60 tValue;     // 0x18
};

struct Map_140085D60
{
    unsigned long long nBuckets;    // 0x00
    Node_140085D60** pBuckets;      // 0x08
    unsigned long long nCount;      // 0x10
};

unsigned long long sub_0000000140064860(const char* pText, unsigned long long nLength);   // 0x0000000140064860
void sub_0000000140086D30(Map_140085D60* pMap, unsigned long long nBuckets);   // 0x0000000140086D30
void sub_0000000140086120(Map_140085D60* pMap);   // 0x0000000140086120
// The first argument is unused by the lookup; the caller leaves the bucket mask there.
Node_140085D60** sub_0000000140086090(unsigned long long nUnused, Node_140085D60** ppBucket, const Key_140085D60* pKey);   // 0x0000000140086090

// The string-keyed map's operator[]: finds the key's value, or adds a node with an empty value for it.
// 0x0000000140085D60
Value_140085D60* sub_0000000140085D60(Map_140085D60* pMap, const Key_140085D60* pKey)
{
    Node_140085D60** pBuckets = pMap->pBuckets;
    if (!pBuckets)
    {
        sub_0000000140086D30(pMap, pMap->nBuckets);
        pBuckets = pMap->pBuckets;
    }
    const unsigned long long nHash = sub_0000000140064860(pKey->pText, pKey->nLength);
    const unsigned long long nMask = pMap->nBuckets - 1;
    Node_140085D60** ppBucket = &pBuckets[nHash & nMask];
    Node_140085D60* pFound = *sub_0000000140086090(nMask, ppBucket, pKey);
    if (pFound)
        return &pFound->tValue;

    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140085D60 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_140085D60* pNode = static_cast<Node_140085D60*>(pfnAlloc(pAllocator, 0x28, 0x10));
    pNode->pNext = *ppBucket;
    pNode->tKey.pText = pKey->pText;
    pNode->tKey.nLength = pKey->nLength;
    pNode->tValue = Value_140085D60();
    *ppBucket = pNode;
    ++pMap->nCount;
    sub_0000000140086120(pMap);
    return &pNode->tValue;
}
