// Finds the node before the first entry whose key equals the given text in a singly-linked bucket; returns the last node when none matches.

#include <cstring>

struct StringView_0000000140077380
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Node_0000000140077380
{
    Node_0000000140077380* pNext;       // 0x00
    StringView_0000000140077380 tKey;   // 0x08
};

inline int Compare(const char* pLeft, unsigned long long nLeftSize, const StringView_0000000140077380& tRight)
{
    unsigned long long nCount = tRight.nSize < nLeftSize ? tRight.nSize : nLeftSize;
    if (nCount)
    {
        int nResult = memcmp(pLeft, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLeftSize - (int)tRight.nSize;
}

// 0x0000000140077380
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey)
{
    Node_0000000140077380* pPrev = pBefore;
    Node_0000000140077380* pNode = pPrev->pNext;
    if (pNode)
    {
        unsigned long long nKeySize = pKey->nSize;
        const char* pKeyData = pKey->pData;
        do
        {
            if (Compare(pKeyData, nKeySize, pNode->tKey) == 0)
                break;
            pPrev = pNode;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return pPrev;
}
