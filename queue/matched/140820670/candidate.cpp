struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

// The node after pNode in order (the header's rightmost link stops the climb at the end).
__forceinline RBNode_140820CD0* Next_140820670(RBNode_140820CD0* pNode)
{
    RBNode_140820CD0* pNext = pNode;
    if (pNext->pRight)
    {
        pNext = pNext->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
    }
    else
    {
        RBNode_140820CD0* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }
    return pNext;
}

struct Range_140820670
{
    RBNode_140820CD0* pFirst;
    RBNode_140820CD0* pLast;
};

struct Tree_140BC4C30
{
    RBNode_140820CD0* pRoot;        // 0x00
    RBNode_140820CD0* pLeftmost;    // 0x08
    RBNode_140820CD0* pRightmost;   // 0x10
};
RBNode_140820CD0* sub_0000000140BC4C30(Tree_140BC4C30* pTree, RBNode_140820CD0* pNode);   // 0x0000000140BC4C30

struct Key_140820670;
struct Map_140820670 : Tree_140BC4C30
{
    Range_140820670 EqualRange(const Key_140820670* pKey);   // 0x0000000140820B60
    unsigned long long Erase(const Key_140820670* pKey);
};

// Erases every node with the key and returns how many there were.
// 0x0000000140820670
unsigned long long Map_140820670::Erase(const Key_140820670* pKey)
{
    Range_140820670 tRange = EqualRange(pKey);
    RBNode_140820CD0* pNode = tRange.pFirst;
    unsigned long long nCount = 0;
    RBNode_140820CD0* pLast = tRange.pLast;
    while (pNode != pLast)
    {
        RBNode_140820CD0* pNext = Next_140820670(pNode);
        sub_0000000140BC4C30(this, pNode);
        ++nCount;
        pNode = pNext;
    }
    return nCount;
}
