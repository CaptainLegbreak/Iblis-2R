extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_0000000140077380(const char* p) : pData(p), nSize(*p ? strlen(p) : 0) {}
};

struct Node_0000000140077380
{
    Node_0000000140077380* pNext;           // 0x00
    StringView_0000000140077380 tKey;       // 0x08
    unsigned char nValue;                   // 0x18
};
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960

// A map from names to values: buckets of singly linked nodes.
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_0000000140077380** ppBuckets;      // 0x08

    Node_0000000140077380* Find(const StringView_0000000140077380& tKey)
{
    Node_0000000140077380** ppBucket = ppBuckets;
    if (!ppBucket)
        return nullptr;
    unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
    nHash &= nBucketCount - 1;
    ppBucket += nHash;
    // The callee never reads its first argument.
    return sub_0000000140077380(nullptr, reinterpret_cast<Node_0000000140077380*>(ppBucket), &tKey)->pNext;
}
};
extern BlzHashTable g_0000000141AD0BD0;   // 0x0000000141AD0BD0

// Looks a name up in the global table and writes the entry's byte; the output is left alone when there is none.
// 0x00000001406989F0
void sub_00000001406989F0(unsigned char* pOut, const char* pName)
{
    StringView_0000000140077380 tKey(pName);
    Node_0000000140077380* const pNode = g_0000000141AD0BD0.Find(tKey);
    if (pNode)
        *pOut = pNode->nValue;
}
