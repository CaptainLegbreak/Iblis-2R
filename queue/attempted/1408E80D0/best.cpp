// Restores the red-black properties of a tree after a black node was removed: pNode (possibly null) took its
// place under pParent; recolours or rotates around pParent and the sibling until the extra black is absorbed.
struct RBNode_1408E80D0
{
    RBNode_1408E80D0* pParent;      // 0x00
    RBNode_1408E80D0* pLeft;        // 0x08
    RBNode_1408E80D0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct Node_1408E82C0;
extern Node_1408E82C0* g_0000000141D0CC00;   // 0x0000000141D0CC00

static __forceinline void RotateLeft_1408E80D0(RBNode_1408E80D0* pNode)
{
    RBNode_1408E80D0* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == (*(RBNode_1408E80D0**)&g_0000000141D0CC00))
        (*(RBNode_1408E80D0**)&g_0000000141D0CC00) = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static __forceinline void RotateRight_1408E80D0(RBNode_1408E80D0* pNode)
{
    RBNode_1408E80D0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == (*(RBNode_1408E80D0**)&g_0000000141D0CC00))
        (*(RBNode_1408E80D0**)&g_0000000141D0CC00) = pChild;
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
// 0x00000001408E82C0
__declspec(noinline) void sub_00000001408E82C0(void* pTree, RBNode_1408E80D0* pNode)
{
    RotateRight_1408E80D0(pNode);
}

// 0x00000001408E8320
__declspec(noinline) void sub_00000001408E8320(void* pTree, RBNode_1408E80D0* pNode)
{
    RotateLeft_1408E80D0(pNode);
}
}

// 0x00000001408E80D0
void sub_00000001408E80D0(void* pTree, RBNode_1408E80D0* pNode, RBNode_1408E80D0* pParent)
{
    while (pNode != (*(RBNode_1408E80D0**)&g_0000000141D0CC00) && (!pNode || pNode->nColor == 1))
    {
        if (pNode == pParent->pLeft)
        {
            RBNode_1408E80D0* pSibling = pParent->pRight;
            if (pSibling->nColor == 0)
            {
                pSibling->nColor = 1;
                pParent->nColor = 0;
                RotateLeft_1408E80D0(pParent);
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
                    sub_00000001408E82C0(&(*(RBNode_1408E80D0**)&g_0000000141D0CC00), pSibling);
                    pSibling = pParent->pRight;
                }
                pSibling->nColor = pParent->nColor;
                pParent->nColor = 1;
                if (pSibling->pRight)
                    pSibling->pRight->nColor = 1;
                sub_00000001408E8320(&(*(RBNode_1408E80D0**)&g_0000000141D0CC00), pParent);
                break;
            }
        }
        else
        {
            RBNode_1408E80D0* pSibling = pParent->pLeft;
            if (pSibling->nColor == 0)
            {
                pSibling->nColor = 1;
                pParent->nColor = 0;
                RotateRight_1408E80D0(pParent);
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
                    sub_00000001408E8320(&(*(RBNode_1408E80D0**)&g_0000000141D0CC00), pSibling);
                    pSibling = pParent->pLeft;
                }
                pSibling->nColor = pParent->nColor;
                pParent->nColor = 1;
                if (pSibling->pLeft)
                    pSibling->pLeft->nColor = 1;
                sub_00000001408E82C0(&(*(RBNode_1408E80D0**)&g_0000000141D0CC00), pParent);
                break;
            }
        }
    }
    if (pNode)
        pNode->nColor = 1;
}
