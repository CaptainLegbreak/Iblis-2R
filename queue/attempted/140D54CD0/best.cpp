extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct StringRef_140D54CD0
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Node_140D54CD0
{
    Node_140D54CD0* pParent;                // 0x00
    Node_140D54CD0* pLeft;                  // 0x08
    Node_140D54CD0* pRight;                 // 0x10
    void* pUnk18;                           // 0x18
    StringRef_140D54CD0 tKey;               // 0x20
};

struct Tree_140D54CD0
{
    Node_140D54CD0* pRoot;                  // 0x00
};

inline int Compare_140D54CD0(const StringRef_140D54CD0& a, const StringRef_140D54CD0& b)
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

inline Node_140D54CD0* Next_140D54CD0(Node_140D54CD0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        Node_140D54CD0* pParent = pNode->pParent;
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
// 0x0000000140D54CD0
unsigned long long sub_0000000140D54CD0(Tree_140D54CD0* pTree, StringRef_140D54CD0 tKey)
{
    Node_140D54CD0* pNode = pTree->pRoot;
    const StringRef_140D54CD0 tLocal = tKey;
    while (pNode)
    {
        if (Compare_140D54CD0(pNode->tKey, tLocal) < 0)
            pNode = pNode->pRight;
        else if (Compare_140D54CD0(tLocal, pNode->tKey) < 0)
            pNode = pNode->pLeft;
        else
        {
            Node_140D54CD0* pEnd = Next_140D54CD0(pNode);
            unsigned long long nCount = 0;
            for (; pNode != pEnd; pNode = Next_140D54CD0(pNode))
                ++nCount;
            return nCount;
        }
    }
    return 0;
}
