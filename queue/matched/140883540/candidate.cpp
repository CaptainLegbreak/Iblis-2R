// 0x0000000140883540  red-black tree: rebalances after inserting a node (the tree's root is a global)

struct Node_140883540
{
    Node_140883540* pParent;    // 0x00
    Node_140883540* pLeft;      // 0x08
    Node_140883540* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

struct Node_140876E90;
extern Node_140876E90* g_0000000141C1DA30;   // 0x0000000141C1DA30

// The tree's root. The tree is a global: LTCG folded `this` to it, so the code reads the global.
inline Node_140883540*& Root_140883540()
{
    return *(Node_140883540**)&g_0000000141C1DA30;
}

enum { kRed_140883540 = 0, kBlack_140883540 = 1 };

struct Tree_140883540
{
    static void RotateLeft(Node_140883540* pWhere)
    {
        Node_140883540* pNode = pWhere->pRight;
        pWhere->pRight = pNode->pLeft;
        if (pNode->pLeft)
            pNode->pLeft->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140883540())
            Root_140883540() = pNode;
        else if (pWhere == pWhere->pParent->pLeft)
            pWhere->pParent->pLeft = pNode;
        else
            pWhere->pParent->pRight = pNode;
        pNode->pLeft = pWhere;
        pWhere->pParent = pNode;
    }

    static void RotateRight(Node_140883540* pWhere)
    {
        Node_140883540* pNode = pWhere->pLeft;
        pWhere->pLeft = pNode->pRight;
        if (pNode->pRight)
            pNode->pRight->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140883540())
            Root_140883540() = pNode;
        else if (pWhere == pWhere->pParent->pRight)
            pWhere->pParent->pRight = pNode;
        else
            pWhere->pParent->pLeft = pNode;
        pNode->pRight = pWhere;
        pWhere->pParent = pNode;
    }

    void InsertFixup(Node_140883540* pNode);
};

// 0x0000000140883540
void Tree_140883540::InsertFixup(Node_140883540* pNode)
{
    while (pNode != Root_140883540() && pNode->pParent->nColor == kRed_140883540)
    {
        Node_140883540* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            Node_140883540* pUncle = pGrand->pRight;
            if (pUncle && pUncle->nColor == kRed_140883540)
            {
                pNode->pParent->nColor = kBlack_140883540;
                pUncle->nColor = kBlack_140883540;
                pGrand->nColor = kRed_140883540;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = kBlack_140883540;
                pGrand->nColor = kRed_140883540;
                RotateRight(pGrand);
            }
        }
        else
        {
            Node_140883540* pUncle = pGrand->pLeft;
            if (pUncle && pUncle->nColor == kRed_140883540)
            {
                pNode->pParent->nColor = kBlack_140883540;
                pUncle->nColor = kBlack_140883540;
                pGrand->nColor = kRed_140883540;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight(pNode);
                }
                pNode->pParent->nColor = kBlack_140883540;
                pGrand->nColor = kRed_140883540;
                RotateLeft(pGrand);
            }
        }
    }
    Root_140883540()->nColor = kBlack_140883540;
}
