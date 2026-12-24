extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct Text_140BB2620
{
    const char* pText;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Node_140BB2620
{
    Node_140BB2620* pNext;      // 0x00
    const char* pText;          // 0x08
    unsigned long long nSize;   // 0x10
};

struct Set_140BB2620
{
    unsigned long long nBuckets;    // 0x00
    Node_140BB2620** ppBuckets;     // 0x08
};

inline int Compare_140BB2620(const char* pText, unsigned long long nSize, const char* pOther, unsigned long long nOther)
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
// 0x0000000140BB2620
unsigned long long sub_0000000140BB2620(const Set_140BB2620* pSet, const Text_140BB2620* pKey)
{
    Node_140BB2620** ppBuckets = pSet->ppBuckets;
    if (!ppBuckets)
        return 0;
    const char* pText = pKey->pText;
    unsigned long long nSize = pKey->nSize;
    unsigned long long nHash = sub_000000014005F960(pText, nSize);
    for (Node_140BB2620* pNode = ppBuckets[(pSet->nBuckets - 1) & nHash]; pNode; pNode = pNode->pNext)
    {
        if (Compare_140BB2620(pText, nSize, pNode->pText, pNode->nSize) == 0)
            return 1;
    }
    return 0;
}
