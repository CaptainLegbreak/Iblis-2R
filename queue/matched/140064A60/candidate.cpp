#include <cstring>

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

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

// Walks a hash bucket's chain from ppBucket and returns the link that points at the node with the key, or the
// chain's last link when it has none. The first argument is never read (LTCG drops its setup at the call sites).
// 0x0000000140064A60
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey)
{
    Node_140C2E2D0* pNode = *ppBucket;
    if (pNode)
    {
        unsigned long long nSize = pKey->nSize;
        const char* pData = pKey->pData;
        do
        {
            if (CompareText(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize) == 0)
                break;
            ppBucket = &pNode->pNext;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return ppBucket;
}
