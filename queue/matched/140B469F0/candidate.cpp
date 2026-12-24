// 0x0000000140B469F0  red-black tree: rebalances after inserting a node (the tree's root is a global)

struct Node_140B469F0
{
    Node_140B469F0* pParent;    // 0x00
    Node_140B469F0* pLeft;      // 0x08
    Node_140B469F0* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

extern Node_140B469F0* g_0000000141C2D538;   // 0x0000000141C2D538

// The tree's root. The tree is a global: LTCG folded `this` to it, so the code reads the global.
inline Node_140B469F0*& Root_140B469F0()
{
    return g_0000000141C2D538;
}

enum { kRed_140B469F0 = 0, kBlack_140B469F0 = 1 };

struct Tree_140B469F0
{
    static void RotateLeft(Node_140B469F0* pWhere)
    {
        Node_140B469F0* pNode = pWhere->pRight;
        pWhere->pRight = pNode->pLeft;
        if (pNode->pLeft)
            pNode->pLeft->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140B469F0())
            Root_140B469F0() = pNode;
        else if (pWhere == pWhere->pParent->pLeft)
            pWhere->pParent->pLeft = pNode;
        else
            pWhere->pParent->pRight = pNode;
        pNode->pLeft = pWhere;
        pWhere->pParent = pNode;
    }

    static void RotateRight(Node_140B469F0* pWhere)
    {
        Node_140B469F0* pNode = pWhere->pLeft;
        pWhere->pLeft = pNode->pRight;
        if (pNode->pRight)
            pNode->pRight->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140B469F0())
            Root_140B469F0() = pNode;
        else if (pWhere == pWhere->pParent->pRight)
            pWhere->pParent->pRight = pNode;
        else
            pWhere->pParent->pLeft = pNode;
        pNode->pRight = pWhere;
        pWhere->pParent = pNode;
    }

    void InsertFixup(Node_140B469F0* pNode);
};

// 0x0000000140B469F0
void Tree_140B469F0::InsertFixup(Node_140B469F0* pNode)
{
    while (pNode != Root_140B469F0() && pNode->pParent->nColor == kRed_140B469F0)
    {
        Node_140B469F0* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            Node_140B469F0* pUncle = pGrand->pRight;
            if (pUncle && pUncle->nColor == kRed_140B469F0)
            {
                pNode->pParent->nColor = kBlack_140B469F0;
                pUncle->nColor = kBlack_140B469F0;
                pGrand->nColor = kRed_140B469F0;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = kBlack_140B469F0;
                pGrand->nColor = kRed_140B469F0;
                RotateRight(pGrand);
            }
        }
        else
        {
            Node_140B469F0* pUncle = pGrand->pLeft;
            if (pUncle && pUncle->nColor == kRed_140B469F0)
            {
                pNode->pParent->nColor = kBlack_140B469F0;
                pUncle->nColor = kBlack_140B469F0;
                pGrand->nColor = kRed_140B469F0;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight(pNode);
                }
                pNode->pParent->nColor = kBlack_140B469F0;
                pGrand->nColor = kRed_140B469F0;
                RotateLeft(pGrand);
            }
        }
    }
    Root_140B469F0()->nColor = kBlack_140B469F0;
}
