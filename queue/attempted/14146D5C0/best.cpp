extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};

inline int Compare_14146D5C0(const String_1400357E0& a, const String_1400357E0& b)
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
struct Node_14146D5C0
{
    Node_14146D5C0* pParent;                // 0x00
    Node_14146D5C0* pLeft;                  // 0x08
    Node_14146D5C0* pRight;                 // 0x10
    char aColor[8];                         // 0x18
    String_1400357E0 tKey;                  // 0x20
    String_1400357E0 tValue;                // 0x48
};

inline Node_14146D5C0* Next_14146D5C0(Node_14146D5C0* pNode)
{
    if (Node_14146D5C0* pRight = pNode->pRight)
    {
        while (pRight->pLeft)
            pRight = pRight->pLeft;
        return pRight;
    }
    Node_14146D5C0* pParent = pNode->pParent;
    while (pNode == pParent->pRight)
    {
        pNode = pParent;
        pParent = pParent->pParent;
    }
    return pNode->pRight != pParent ? pParent : pNode;
}

// std::equal over two ranges of string pairs.
// 0x000000014146D5C0
bool sub_000000014146D5C0(Node_14146D5C0* pFirst1, Node_14146D5C0* pLast1, Node_14146D5C0* pFirst2, Node_14146D5C0* pLast2)
{
    for (; pFirst1 != pLast1; pFirst1 = Next_14146D5C0(pFirst1), pFirst2 = Next_14146D5C0(pFirst2))
    {
        if (pFirst2 == pLast2)
            return false;
        if (Compare_14146D5C0(pFirst1->tKey, pFirst2->tKey) || Compare_14146D5C0(pFirst1->tValue, pFirst2->tValue))
            return false;
    }
    return pFirst2 == pLast2;
}
