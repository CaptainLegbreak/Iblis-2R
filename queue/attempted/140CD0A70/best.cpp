extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct StringRef_140CD0A70
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Node_140CD0A70
{
    Node_140CD0A70* pParent;                // 0x00
    Node_140CD0A70* pLeft;                  // 0x08
    Node_140CD0A70* pRight;                 // 0x10
    void* pUnk18;                           // 0x18
    StringRef_140CD0A70 tKey;               // 0x20
};

struct Tree_140CD0A70
{
    Node_140CD0A70* pRoot;                  // 0x00
};

inline int Compare_140CD0A70(const StringRef_140CD0A70& a, const StringRef_140CD0A70& b)
{
    unsigned long long nCount = b.nLength < a.nLength ? b.nLength : a.nLength;
    if (nCount != 0)
    {
        int nResult = memcmp(a.pData, b.pData, nCount);
        if (nResult != 0)
            return nResult;
    }
    return (int)a.nLength - (int)b.nLength;
}

inline Node_140CD0A70* Next_140CD0A70(Node_140CD0A70* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        Node_140CD0A70* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

// Counts the entries whose string key equals the given one (0 or 1 in this unique-key tree).
// 0x0000000140CD0A70
unsigned long long sub_0000000140CD0A70(Tree_140CD0A70* pTree, StringRef_140CD0A70 tKey)
{
    Node_140CD0A70* pNode = pTree->pRoot;
    const StringRef_140CD0A70 tLocal = tKey;
    while (pNode)
    {
        if (Compare_140CD0A70(pNode->tKey, tLocal) < 0)
            pNode = pNode->pRight;
        else if (Compare_140CD0A70(tLocal, pNode->tKey) < 0)
            pNode = pNode->pLeft;
        else
        {
            Node_140CD0A70* pEnd = Next_140CD0A70(pNode);
            unsigned long long nCount = 0;
            for (; pNode != pEnd; pNode = Next_140CD0A70(pNode))
                ++nCount;
            return nCount;
        }
    }
    return 0;
}
