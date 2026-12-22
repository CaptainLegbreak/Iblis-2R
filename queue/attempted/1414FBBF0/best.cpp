extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};

inline int Compare_1414FBBF0(const String_140035890& a, const String_140035890& b)
{
    unsigned long long n = b.nSize < a.nSize ? b.nSize : a.nSize;
    if (n)
    {
        int r = memcmp(a.pData, b.pData, n);
        if (r)
            return r;
    }
    return (int)(a.nSize - b.nSize);
}

// A tree node (parent, left, right) holding a pair of strings.
struct Node_1414FBBF0
{
    Node_1414FBBF0* pParent;                // 0x00
    Node_1414FBBF0* pLeft;                  // 0x08
    Node_1414FBBF0* pRight;                 // 0x10
    char aColor[8];                         // 0x18
    String_140035890 tKey;                  // 0x20
    String_140035890 tValue;                // 0x48
};

inline Node_1414FBBF0* Next_1414FBBF0(Node_1414FBBF0* pNode)
{
    if (Node_1414FBBF0* pRight = pNode->pRight)
    {
        while (pRight->pLeft)
            pRight = pRight->pLeft;
        return pRight;
    }
    Node_1414FBBF0* pParent = pNode->pParent;
    while (pNode == pParent->pRight)
    {
        pNode = pParent;
        pParent = pParent->pParent;
    }
    return pNode->pRight != pParent ? pParent : pNode;
}

// std::equal over two ranges of string pairs.
// 0x00000001414FBBF0
bool sub_00000001414FBBF0(Node_1414FBBF0* pFirst1, Node_1414FBBF0* pLast1, Node_1414FBBF0* pFirst2, Node_1414FBBF0* pLast2)
{
    for (; pFirst1 != pLast1; pFirst1 = Next_1414FBBF0(pFirst1), pFirst2 = Next_1414FBBF0(pFirst2))
    {
        if (pFirst2 == pLast2)
            return false;
        if (Compare_1414FBBF0(pFirst1->tKey, pFirst2->tKey) || Compare_1414FBBF0(pFirst1->tValue, pFirst2->tValue))
            return false;
    }
    return pFirst2 == pLast2;
}
