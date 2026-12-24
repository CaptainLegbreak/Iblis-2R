struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

// The node after pNode in order (the header's rightmost link stops the climb at the end).
__forceinline RBNode_1407AFBB0* Next_1407AF550(RBNode_1407AFBB0* pNode)
{
    RBNode_1407AFBB0* pNext = pNode;
    if (pNext->pRight)
    {
        pNext = pNext->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
    }
    else
    {
        RBNode_1407AFBB0* pUp = pNext->pParent;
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

struct Range_1407AF550
{
    RBNode_1407AFBB0* pFirst;
    RBNode_1407AFBB0* pLast;
};

struct Tree_140B4A8F0
{
    RBNode_1407AFBB0* pRoot;        // 0x00
    RBNode_1407AFBB0* pLeftmost;    // 0x08
    RBNode_1407AFBB0* pRightmost;   // 0x10
};
RBNode_1407AFBB0* sub_0000000140B4A8F0(Tree_140B4A8F0* pTree, RBNode_1407AFBB0* pNode);   // 0x0000000140B4A8F0

struct Key_1407AF550;
struct Map_1407AF550 : Tree_140B4A8F0
{
    Range_1407AF550 EqualRange(const Key_1407AF550* pKey);   // 0x00000001407AFA40
    unsigned long long Erase(const Key_1407AF550* pKey);
};

// Erases every node with the key and returns how many there were.
// 0x00000001407AF550
unsigned long long Map_1407AF550::Erase(const Key_1407AF550* pKey)
{
    Range_1407AF550 tRange = EqualRange(pKey);
    RBNode_1407AFBB0* pNode = tRange.pFirst;
    unsigned long long nCount = 0;
    RBNode_1407AFBB0* pLast = tRange.pLast;
    while (pNode != pLast)
    {
        RBNode_1407AFBB0* pNext = Next_1407AF550(pNode);
        sub_0000000140B4A8F0(this, pNode);
        ++nCount;
        pNode = pNext;
    }
    return nCount;
}
