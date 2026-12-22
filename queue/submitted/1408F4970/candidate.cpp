// 0x00000001408F4970  red-black tree: rebalances after inserting a node (the tree's root is a global)

struct Node_1408F4970
{
    Node_1408F4970* pParent;    // 0x00
    Node_1408F4970* pLeft;      // 0x08
    Node_1408F4970* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

struct Node_1408E82C0;
extern Node_1408E82C0* g_0000000141D0CC00;   // 0x0000000141D0CC00

// The tree's root. The tree is a global: LTCG folded `this` to it, so the code reads the global.
inline Node_1408F4970*& Root_1408F4970()
{
    return *(Node_1408F4970**)&g_0000000141D0CC00;
}

enum { kRed_1408F4970 = 0, kBlack_1408F4970 = 1 };

struct Tree_1408F4970
{
    static void RotateLeft(Node_1408F4970* pWhere)
    {
        Node_1408F4970* pNode = pWhere->pRight;
        pWhere->pRight = pNode->pLeft;
        if (pNode->pLeft)
            pNode->pLeft->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_1408F4970())
            Root_1408F4970() = pNode;
        else if (pWhere == pWhere->pParent->pLeft)
            pWhere->pParent->pLeft = pNode;
        else
            pWhere->pParent->pRight = pNode;
        pNode->pLeft = pWhere;
        pWhere->pParent = pNode;
    }

    static void RotateRight(Node_1408F4970* pWhere)
    {
        Node_1408F4970* pNode = pWhere->pLeft;
        pWhere->pLeft = pNode->pRight;
        if (pNode->pRight)
            pNode->pRight->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_1408F4970())
            Root_1408F4970() = pNode;
        else if (pWhere == pWhere->pParent->pRight)
            pWhere->pParent->pRight = pNode;
        else
            pWhere->pParent->pLeft = pNode;
        pNode->pRight = pWhere;
        pWhere->pParent = pNode;
    }

    void InsertFixup(Node_1408F4970* pNode);
};

// 0x00000001408F4970
void Tree_1408F4970::InsertFixup(Node_1408F4970* pNode)
{
    while (pNode != Root_1408F4970() && pNode->pParent->nColor == kRed_1408F4970)
    {
        Node_1408F4970* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            Node_1408F4970* pUncle = pGrand->pRight;
            if (pUncle && pUncle->nColor == kRed_1408F4970)
            {
                pNode->pParent->nColor = kBlack_1408F4970;
                pUncle->nColor = kBlack_1408F4970;
                pGrand->nColor = kRed_1408F4970;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = kBlack_1408F4970;
                pGrand->nColor = kRed_1408F4970;
                RotateRight(pGrand);
            }
        }
        else
        {
            Node_1408F4970* pUncle = pGrand->pLeft;
            if (pUncle && pUncle->nColor == kRed_1408F4970)
            {
                pNode->pParent->nColor = kBlack_1408F4970;
                pUncle->nColor = kBlack_1408F4970;
                pGrand->nColor = kRed_1408F4970;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight(pNode);
                }
                pNode->pParent->nColor = kBlack_1408F4970;
                pGrand->nColor = kRed_1408F4970;
                RotateLeft(pGrand);
            }
        }
    }
    Root_1408F4970()->nColor = kBlack_1408F4970;
}
