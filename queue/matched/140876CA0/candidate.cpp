// Restores the red-black properties of a tree after a black node was removed: pNode (possibly null) took its
// place under pParent; recolours or rotates around pParent and the sibling until the extra black is absorbed.
struct RBNode_140876CA0
{
    RBNode_140876CA0* pParent;      // 0x00
    RBNode_140876CA0* pLeft;        // 0x08
    RBNode_140876CA0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct Node_140876E90;
extern Node_140876E90* g_0000000141C1DA30;   // 0x0000000141C1DA30

static __forceinline void RotateLeft_140876CA0(RBNode_140876CA0* pNode)
{
    RBNode_140876CA0* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == (*(RBNode_140876CA0**)&g_0000000141C1DA30))
        (*(RBNode_140876CA0**)&g_0000000141C1DA30) = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static __forceinline void RotateRight_140876CA0(RBNode_140876CA0* pNode)
{
    RBNode_140876CA0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == (*(RBNode_140876CA0**)&g_0000000141C1DA30))
        (*(RBNode_140876CA0**)&g_0000000141C1DA30) = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// The two rotations are calls of their own where the compiler no longer inlines them.
namespace
{
// 0x0000000140876E90
__declspec(noinline) void sub_0000000140876E90(void* pTree, RBNode_140876CA0* pNode)
{
    RotateRight_140876CA0(pNode);
}

// 0x0000000140876EF0
__declspec(noinline) void sub_0000000140876EF0(void* pTree, RBNode_140876CA0* pNode)
{
    RotateLeft_140876CA0(pNode);
}
}

// 0x0000000140876CA0
void sub_0000000140876CA0(void* pTree, RBNode_140876CA0* pNode, RBNode_140876CA0* pParent)
{
    while (pNode != (*(RBNode_140876CA0**)&g_0000000141C1DA30) && (!pNode || pNode->nColor == 1))
    {
        if (pNode == pParent->pLeft)
        {
            RBNode_140876CA0* pSibling = pParent->pRight;
            if (pSibling->nColor == 0)
            {
                pSibling->nColor = 1;
                pParent->nColor = 0;
                RotateLeft_140876CA0(pParent);
                pSibling = pParent->pRight;
            }
            if ((!pSibling->pLeft || pSibling->pLeft->nColor == 1) && (!pSibling->pRight || pSibling->pRight->nColor == 1))
            {
                pSibling->nColor = 0;
                pNode = pParent;
                pParent = pParent->pParent;
            }
            else
            {
                if (!pSibling->pRight || pSibling->pRight->nColor == 1)
                {
                    pSibling->pLeft->nColor = 1;
                    pSibling->nColor = 0;
                    sub_0000000140876E90(&(*(RBNode_140876CA0**)&g_0000000141C1DA30), pSibling);
                    pSibling = pParent->pRight;
                }
                pSibling->nColor = pParent->nColor;
                pParent->nColor = 1;
                if (pSibling->pRight)
                    pSibling->pRight->nColor = 1;
                sub_0000000140876EF0(&(*(RBNode_140876CA0**)&g_0000000141C1DA30), pParent);
                break;
            }
        }
        else
        {
            RBNode_140876CA0* pSibling = pParent->pLeft;
            if (pSibling->nColor == 0)
            {
                pSibling->nColor = 1;
                pParent->nColor = 0;
                RotateRight_140876CA0(pParent);
                pSibling = pParent->pLeft;
            }
            if ((!pSibling->pRight || pSibling->pRight->nColor == 1) && (!pSibling->pLeft || pSibling->pLeft->nColor == 1))
            {
                pSibling->nColor = 0;
                pNode = pParent;
                pParent = pParent->pParent;
            }
            else
            {
                if (!pSibling->pLeft || pSibling->pLeft->nColor == 1)
                {
                    pSibling->pRight->nColor = 1;
                    pSibling->nColor = 0;
                    sub_0000000140876EF0(&(*(RBNode_140876CA0**)&g_0000000141C1DA30), pSibling);
                    pSibling = pParent->pLeft;
                }
                pSibling->nColor = pParent->nColor;
                pParent->nColor = 1;
                if (pSibling->pLeft)
                    pSibling->pLeft->nColor = 1;
                sub_0000000140876E90(&(*(RBNode_140876CA0**)&g_0000000141C1DA30), pParent);
                break;
            }
        }
    }
    if (pNode)
        pNode->nColor = 1;
}
