// Runs sub_0000000140362C30 on a node, then on each of its siblings (the parent's other children) while the parent's
// limit at +0x08 stays above its count at +0x04.
struct Node_140362D30
{
    char unk0x00[0x04];
    int nCount;                             // 0x04
    int nLimit;                             // 0x08
    char unk0x0C[0x10 - 0x0C];
    Node_140362D30* pLink;                  // 0x10  parent, or the first child of a parent
    Node_140362D30* pNext;                  // 0x18
};

void sub_0000000140362C30(void* pFirst, void* pSecond, Node_140362D30* pNode, int nFlags);   // 0x0000000140362C30

// 0x0000000140362D30
void sub_0000000140362D30(void* pFirst, void* pSecond, Node_140362D30* pNode)
{
    Node_140362D30* pParent = pNode->pLink;
    sub_0000000140362C30(pFirst, pSecond, pNode, 0);
    if (!pParent)
        return;

    for (Node_140362D30* pChild = pParent->pLink; pChild; pChild = pChild->pNext)
    {
        if (pParent->nLimit <= pParent->nCount)
            break;
        if (pChild != pNode)
            sub_0000000140362C30(pFirst, pSecond, pChild, 0);
    }
}
