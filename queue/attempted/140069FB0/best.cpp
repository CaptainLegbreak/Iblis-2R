extern "C" int memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

// A chained node keyed by a string view; the next link is its first member.
struct Node_140069FB0
{
    Node_140069FB0* pNext;                  // 0x00
    const char* pKey;                       // 0x08
    unsigned long long nKeyLength;          // 0x10
};

struct StringView_140069FB0
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

inline int Compare_140069FB0(unsigned long long nKeyLength, const char* pData, const Node_140069FB0* pNode)
{
    unsigned long long nLength = pNode->nKeyLength;
    unsigned long long nCompare = nLength >= nKeyLength ? nKeyLength : nLength;
    int nResult = nCompare ? memcmp(pData, pNode->pKey, nCompare) : 0;
    if (!nResult)
        nResult = static_cast<int>(nKeyLength) - static_cast<int>(nLength);
    return nResult;
}

// Walks a chain from the given link and returns the link that points at the node with the key, or the last link.
// 0x0000000140069FB0
Node_140069FB0** sub_0000000140069FB0(void* pThis, Node_140069FB0** ppLink, StringView_140069FB0 tKey)
{
    Node_140069FB0* pNode = *ppLink;
    if (pNode)
    {
        unsigned long long nKeyLength = tKey.nLength;
        const char* pData = tKey.pData;
        do
        {
            if (!Compare_140069FB0(nKeyLength, pData, pNode))
                break;
            ppLink = &pNode->pNext;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return ppLink;
}
