// Finds the node before the first entry whose key equals the given text in a singly-linked bucket; returns the last node when none matches.
extern "C" int memcmp(const void* p1, const void* p2, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct StringView_0000000140086090
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Node_0000000140086090
{
    Node_0000000140086090* pNext;       // 0x00
    StringView_0000000140086090 tKey;   // 0x08
};

inline int Compare(const char* pLeft, unsigned long long nLeftSize, const StringView_0000000140086090& tRight)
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

// 0x0000000140086090
Node_0000000140086090* sub_0000000140086090(void* pTable, Node_0000000140086090* pBefore, const StringView_0000000140086090* pKey)
{
    Node_0000000140086090* pPrev = pBefore;
    Node_0000000140086090* pNode = pPrev->pNext;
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
