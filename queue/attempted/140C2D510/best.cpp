extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct Text_140C2D510
{
    const char* pText;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Node_140C2D510
{
    Node_140C2D510* pNext;      // 0x00
    const char* pText;          // 0x08
    unsigned long long nSize;   // 0x10
};

struct Set_140C2D510
{
    unsigned long long nBuckets;    // 0x00
    Node_140C2D510** ppBuckets;     // 0x08
};

inline int Compare_140C2D510(const char* pText, unsigned long long nSize, const char* pOther, unsigned long long nOther)
{
    unsigned long long nCount = nOther >= nSize ? nSize : nOther;
    if (nCount)
    {
        int nOrder = memcmp(pText, pOther, nCount);
        if (nOrder)
            return nOrder;
    }
    return (int)(nSize - nOther);
}

// Counts the entries equal to the text (0 or 1).
// 0x0000000140C2D510
unsigned long long sub_0000000140C2D510(const Set_140C2D510* pSet, const Text_140C2D510* pKey)
{
    Node_140C2D510** ppBuckets = pSet->ppBuckets;
    if (!ppBuckets)
        return 0;
    const char* pText = pKey->pText;
    unsigned long long nSize = pKey->nSize;
    unsigned long long nHash = sub_0000000140064860(pText, nSize);
    for (Node_140C2D510* pNode = ppBuckets[(pSet->nBuckets - 1) & nHash]; pNode; pNode = pNode->pNext)
    {
        if (Compare_140C2D510(pText, nSize, pNode->pText, pNode->nSize) == 0)
            return 1;
    }
    return 0;
}
