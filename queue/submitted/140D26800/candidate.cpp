struct TreeNode_140D26800
{
    TreeNode_140D26800* pParent;            // 0x00
    TreeNode_140D26800* pLeft;              // 0x08
    TreeNode_140D26800* pRight;             // 0x10
    char unk0x18[0x38];
    unsigned char nState;                   // 0x50
};

struct TreeHead_140D26800
{
    TreeNode_140D26800* pRoot;              // 0x00
    TreeNode_140D26800* pLeftmost;          // 0x08
    TreeNode_140D26800* pRightmost;         // 0x10
};

struct Iterator_140D26800
{
    TreeNode_140D26800* pNode;

    void operator++()
    {
        TreeNode_140D26800* pChild = pNode;
        TreeNode_140D26800* pNext = pNode->pRight;
        if (pNext)
        {
            pNode = pNext;
            while ((pNext = pNode->pLeft) != 0)
                pNode = pNext;
        }
        else
        {
            TreeNode_140D26800* pParent = pNode->pParent;
            while (pChild == pParent->pRight)
            {
                pChild = pParent;
                pParent = pParent->pParent;
            }
            pNode = pChild->pRight != pParent ? pParent : pChild;
        }
    }
};

struct Owner_140D26800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void SetState(unsigned char nState, void* p2, void* p3);

    char unk0x08[0x20];
    unsigned char nState;                   // 0x28
    char unk0x29[0x1F];
    TreeHead_140D26800 tHead;               // 0x48

    void Refresh();
};

// Works out the common state of every child (2 when they differ) and passes it to SetState when it changed.
// 0x0000000140D26800
void Owner_140D26800::Refresh()
{
    TreeNode_140D26800* pEnd = (TreeNode_140D26800*)&tHead;
    Iterator_140D26800 it = { tHead.pLeftmost };
    if (it.pNode == pEnd)
        return;
    unsigned char nCommon = it.pNode->nState;
    do
    {
        if (nCommon != it.pNode->nState)
        {
            nCommon = 2;
            break;
        }
        ++it;
    } while (it.pNode != pEnd);
    if (nState == nCommon)
        return;
    SetState(nCommon, 0, 0);
}
