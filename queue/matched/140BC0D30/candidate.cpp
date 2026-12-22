// 0x0000000140BC0D30  red-black tree: rebalances after inserting a node (the tree's root is a global)

struct Node_140BC0D30
{
    Node_140BC0D30* pParent;    // 0x00
    Node_140BC0D30* pLeft;      // 0x08
    Node_140BC0D30* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

extern Node_140BC0D30* g_0000000141D1CA10;   // 0x0000000141D1CA10

// The tree's root. The tree is a global: LTCG folded `this` to it, so the code reads the global.
inline Node_140BC0D30*& Root_140BC0D30()
{
    return g_0000000141D1CA10;
}

enum { kRed_140BC0D30 = 0, kBlack_140BC0D30 = 1 };

struct Tree_140BC0D30
{
    static void RotateLeft(Node_140BC0D30* pWhere)
    {
        Node_140BC0D30* pNode = pWhere->pRight;
        pWhere->pRight = pNode->pLeft;
        if (pNode->pLeft)
            pNode->pLeft->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140BC0D30())
            Root_140BC0D30() = pNode;
        else if (pWhere == pWhere->pParent->pLeft)
            pWhere->pParent->pLeft = pNode;
        else
            pWhere->pParent->pRight = pNode;
        pNode->pLeft = pWhere;
        pWhere->pParent = pNode;
    }

    static void RotateRight(Node_140BC0D30* pWhere)
    {
        Node_140BC0D30* pNode = pWhere->pLeft;
        pWhere->pLeft = pNode->pRight;
        if (pNode->pRight)
            pNode->pRight->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140BC0D30())
            Root_140BC0D30() = pNode;
        else if (pWhere == pWhere->pParent->pRight)
            pWhere->pParent->pRight = pNode;
        else
            pWhere->pParent->pLeft = pNode;
        pNode->pRight = pWhere;
        pWhere->pParent = pNode;
    }

    void InsertFixup(Node_140BC0D30* pNode);
};

// 0x0000000140BC0D30
void Tree_140BC0D30::InsertFixup(Node_140BC0D30* pNode)
{
    while (pNode != Root_140BC0D30() && pNode->pParent->nColor == kRed_140BC0D30)
    {
        Node_140BC0D30* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            Node_140BC0D30* pUncle = pGrand->pRight;
            if (pUncle && pUncle->nColor == kRed_140BC0D30)
            {
                pNode->pParent->nColor = kBlack_140BC0D30;
                pUncle->nColor = kBlack_140BC0D30;
                pGrand->nColor = kRed_140BC0D30;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = kBlack_140BC0D30;
                pGrand->nColor = kRed_140BC0D30;
                RotateRight(pGrand);
            }
        }
        else
        {
            Node_140BC0D30* pUncle = pGrand->pLeft;
            if (pUncle && pUncle->nColor == kRed_140BC0D30)
            {
                pNode->pParent->nColor = kBlack_140BC0D30;
                pUncle->nColor = kBlack_140BC0D30;
                pGrand->nColor = kRed_140BC0D30;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight(pNode);
                }
                pNode->pParent->nColor = kBlack_140BC0D30;
                pGrand->nColor = kRed_140BC0D30;
                RotateLeft(pGrand);
            }
        }
    }
    Root_140BC0D30()->nColor = kBlack_140BC0D30;
}
