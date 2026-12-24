// 0x0000000140BEF780  red-black tree: rebalances after inserting a node (the tree's root is a global)

struct Node_140BEF780
{
    Node_140BEF780* pParent;    // 0x00
    Node_140BEF780* pLeft;      // 0x08
    Node_140BEF780* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

struct Global_14153C970 { void* pHead; };
extern Global_14153C970 g_0000000141D68708;   // 0x0000000141D68708

// The tree's root. The tree is the one global above: LTCG folded `this` to it, so the code reads the global.
inline Node_140BEF780*& Root_140BEF780()
{
    return *(Node_140BEF780**)&g_0000000141D68708.pHead;
}

enum { kRed_140BEF780 = 0, kBlack_140BEF780 = 1 };

struct Tree_140BEF780
{
    static void RotateLeft(Node_140BEF780* pWhere)
    {
        Node_140BEF780* pNode = pWhere->pRight;
        pWhere->pRight = pNode->pLeft;
        if (pNode->pLeft)
            pNode->pLeft->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140BEF780())
            Root_140BEF780() = pNode;
        else if (pWhere == pWhere->pParent->pLeft)
            pWhere->pParent->pLeft = pNode;
        else
            pWhere->pParent->pRight = pNode;
        pNode->pLeft = pWhere;
        pWhere->pParent = pNode;
    }

    static void RotateRight(Node_140BEF780* pWhere)
    {
        Node_140BEF780* pNode = pWhere->pLeft;
        pWhere->pLeft = pNode->pRight;
        if (pNode->pRight)
            pNode->pRight->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140BEF780())
            Root_140BEF780() = pNode;
        else if (pWhere == pWhere->pParent->pRight)
            pWhere->pParent->pRight = pNode;
        else
            pWhere->pParent->pLeft = pNode;
        pNode->pRight = pWhere;
        pWhere->pParent = pNode;
    }

    void InsertFixup(Node_140BEF780* pNode);
};

// 0x0000000140BEF780
void Tree_140BEF780::InsertFixup(Node_140BEF780* pNode)
{
    while (pNode != Root_140BEF780() && pNode->pParent->nColor == kRed_140BEF780)
    {
        Node_140BEF780* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            Node_140BEF780* pUncle = pGrand->pRight;
            if (pUncle && pUncle->nColor == kRed_140BEF780)
            {
                pNode->pParent->nColor = kBlack_140BEF780;
                pUncle->nColor = kBlack_140BEF780;
                pGrand->nColor = kRed_140BEF780;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = kBlack_140BEF780;
                pGrand->nColor = kRed_140BEF780;
                RotateRight(pGrand);
            }
        }
        else
        {
            Node_140BEF780* pUncle = pGrand->pLeft;
            if (pUncle && pUncle->nColor == kRed_140BEF780)
            {
                pNode->pParent->nColor = kBlack_140BEF780;
                pUncle->nColor = kBlack_140BEF780;
                pGrand->nColor = kRed_140BEF780;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight(pNode);
                }
                pNode->pParent->nColor = kBlack_140BEF780;
                pGrand->nColor = kRed_140BEF780;
                RotateLeft(pGrand);
            }
        }
    }
    Root_140BEF780()->nColor = kBlack_140BEF780;
}
