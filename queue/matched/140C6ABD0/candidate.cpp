// 0x0000000140C6ABD0  red-black tree: rebalances after inserting a node (the tree's root is a global)

struct Node_140C6ABD0
{
    Node_140C6ABD0* pParent;    // 0x00
    Node_140C6ABD0* pLeft;      // 0x08
    Node_140C6ABD0* pRight;     // 0x10
    unsigned char nColor;       // 0x18  0 red, 1 black
};

struct Global_1415CB160 { void* pHead; };
extern Global_1415CB160 g_0000000141E57AD8;   // 0x0000000141E57AD8

// The tree's root. The tree is the one global above: LTCG folded `this` to it, so the code reads the global.
inline Node_140C6ABD0*& Root_140C6ABD0()
{
    return *(Node_140C6ABD0**)&g_0000000141E57AD8.pHead;
}

enum { kRed_140C6ABD0 = 0, kBlack_140C6ABD0 = 1 };

struct Tree_140C6ABD0
{
    static void RotateLeft(Node_140C6ABD0* pWhere)
    {
        Node_140C6ABD0* pNode = pWhere->pRight;
        pWhere->pRight = pNode->pLeft;
        if (pNode->pLeft)
            pNode->pLeft->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140C6ABD0())
            Root_140C6ABD0() = pNode;
        else if (pWhere == pWhere->pParent->pLeft)
            pWhere->pParent->pLeft = pNode;
        else
            pWhere->pParent->pRight = pNode;
        pNode->pLeft = pWhere;
        pWhere->pParent = pNode;
    }

    static void RotateRight(Node_140C6ABD0* pWhere)
    {
        Node_140C6ABD0* pNode = pWhere->pLeft;
        pWhere->pLeft = pNode->pRight;
        if (pNode->pRight)
            pNode->pRight->pParent = pWhere;
        pNode->pParent = pWhere->pParent;
        if (pWhere == Root_140C6ABD0())
            Root_140C6ABD0() = pNode;
        else if (pWhere == pWhere->pParent->pRight)
            pWhere->pParent->pRight = pNode;
        else
            pWhere->pParent->pLeft = pNode;
        pNode->pRight = pWhere;
        pWhere->pParent = pNode;
    }

    void InsertFixup(Node_140C6ABD0* pNode);
};

// 0x0000000140C6ABD0
void Tree_140C6ABD0::InsertFixup(Node_140C6ABD0* pNode)
{
    while (pNode != Root_140C6ABD0() && pNode->pParent->nColor == kRed_140C6ABD0)
    {
        Node_140C6ABD0* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            Node_140C6ABD0* pUncle = pGrand->pRight;
            if (pUncle && pUncle->nColor == kRed_140C6ABD0)
            {
                pNode->pParent->nColor = kBlack_140C6ABD0;
                pUncle->nColor = kBlack_140C6ABD0;
                pGrand->nColor = kRed_140C6ABD0;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = kBlack_140C6ABD0;
                pGrand->nColor = kRed_140C6ABD0;
                RotateRight(pGrand);
            }
        }
        else
        {
            Node_140C6ABD0* pUncle = pGrand->pLeft;
            if (pUncle && pUncle->nColor == kRed_140C6ABD0)
            {
                pNode->pParent->nColor = kBlack_140C6ABD0;
                pUncle->nColor = kBlack_140C6ABD0;
                pGrand->nColor = kRed_140C6ABD0;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight(pNode);
                }
                pNode->pParent->nColor = kBlack_140C6ABD0;
                pGrand->nColor = kRed_140C6ABD0;
                RotateLeft(pGrand);
            }
        }
    }
    Root_140C6ABD0()->nColor = kBlack_140C6ABD0;
}
