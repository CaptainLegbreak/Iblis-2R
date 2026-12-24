// Top-down splay of a binary search tree on a (64-bit, 32-bit) key: brings the node with the key, or the last node
// on its search path, to the root and returns it.
struct Key_140B19900
{
    long long nHigh;                        // 0x00
    int nLow;                               // 0x08
};

inline int Compare_140B19900(const Key_140B19900& tA, const Key_140B19900& tB)
{
    if (tA.nHigh < tB.nHigh)
        return -1;
    if (tA.nHigh > tB.nHigh)
        return 1;
    if (tA.nLow < tB.nLow)
        return -1;
    if (tA.nLow > tB.nLow)
        return 1;
    return 0;
}

struct Node_140B19900
{
    Node_140B19900* pLeft;                  // 0x00
    Node_140B19900* pRight;                 // 0x08
    char aUnk10[0x10];                      // 0x10
    Key_140B19900 tKey;                     // 0x20
    void* p30;                              // 0x30
};

// 0x0000000140B19900
Node_140B19900* sub_0000000140B19900(Key_140B19900 tKey, Node_140B19900* pTree)
{
    Node_140B19900 tHeader;
    Node_140B19900* pLeftTail;
    Node_140B19900* pRightTail;
    Node_140B19900* pChild;

    if (!pTree)
        return pTree;
    tHeader.pLeft = tHeader.pRight = nullptr;
    pLeftTail = pRightTail = &tHeader;
    for (;;)
    {
        if (Compare_140B19900(tKey, pTree->tKey) < 0)
        {
            if (!pTree->pLeft)
                break;
            if (Compare_140B19900(tKey, pTree->pLeft->tKey) < 0)
            {
                pChild = pTree->pLeft;
                pTree->pLeft = pChild->pRight;
                pChild->pRight = pTree;
                pTree = pChild;
                if (!pTree->pLeft)
                    break;
            }
            pRightTail->pLeft = pTree;
            pRightTail = pTree;
            pTree = pTree->pLeft;
        }
        else if (Compare_140B19900(tKey, pTree->tKey) > 0)
        {
            if (!pTree->pRight)
                break;
            if (Compare_140B19900(tKey, pTree->pRight->tKey) > 0)
            {
                pChild = pTree->pRight;
                pTree->pRight = pChild->pLeft;
                pChild->pLeft = pTree;
                pTree = pChild;
                if (!pTree->pRight)
                    break;
            }
            pLeftTail->pRight = pTree;
            pLeftTail = pTree;
            pTree = pTree->pRight;
        }
        else
            break;
    }
    pLeftTail->pRight = pTree->pLeft;
    pRightTail->pLeft = pTree->pRight;
    pTree->pLeft = tHeader.pRight;
    pTree->pRight = tHeader.pLeft;
    return pTree;
}
