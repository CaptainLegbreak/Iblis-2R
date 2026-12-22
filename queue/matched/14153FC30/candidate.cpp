[[noreturn]] void _Xlength_error(const char* szMessage);   // 0x00000001415473C8

struct TreeNode141540970
{
    TreeNode141540970* pLeft;
    TreeNode141540970* pParent;
    TreeNode141540970* pRight;
    char nColor;
    char bIsNil;
};

struct Tree141540970
{
    TreeNode141540970* pHead;              // 0x00
    unsigned long long nSize;           // 0x08

    TreeNode141540970* sub_000000014153FBD0(void* pValue);   // 0x000000014153FBD0
    void Rrotate(TreeNode141540970* pWhere);   // 0x0000000141540970
    struct Iterator_14153FC30 InsertAt(bool bAddLeft, TreeNode141540970* pWhere, void* pValue);
    void RotateLeft(TreeNode141540970* pWhere);
    void RotateRight(TreeNode141540970* pWhere);
};

struct Iterator_14153FC30
{
    Iterator_14153FC30(TreeNode141540970* p) : pNode(p) {}
    TreeNode141540970* pNode;           // 0x00
};

inline void Tree141540970::RotateLeft(TreeNode141540970* pWhere)
{
    TreeNode141540970* pNode = pWhere->pRight;
    pWhere->pRight = pNode->pLeft;
    if (!pNode->pLeft->bIsNil)
        pNode->pLeft->pParent = pWhere;
    pNode->pParent = pWhere->pParent;
    if (pWhere == pHead->pParent)
        pHead->pParent = pNode;
    else if (pWhere == pWhere->pParent->pLeft)
        pWhere->pParent->pLeft = pNode;
    else
        pWhere->pParent->pRight = pNode;
    pNode->pLeft = pWhere;
    pWhere->pParent = pNode;
}

inline void Tree141540970::RotateRight(TreeNode141540970* pWhere)
{
    TreeNode141540970* pNode = pWhere->pLeft;
    pWhere->pLeft = pNode->pRight;
    if (!pNode->pRight->bIsNil)
        pNode->pRight->pParent = pWhere;
    pNode->pParent = pWhere->pParent;
    if (pWhere == pHead->pParent)
        pHead->pParent = pNode;
    else if (pWhere == pWhere->pParent->pRight)
        pWhere->pParent->pRight = pNode;
    else
        pWhere->pParent->pLeft = pNode;
    pNode->pRight = pWhere;
    pWhere->pParent = pNode;
}

// std::_Tree::_Insert_at: makes a node for the value, links it under pWhere on the given side and rebalances the red-black
// tree (colour 0 red, 1 black).
// 0x000000014153FC30
Iterator_14153FC30 Tree141540970::InsertAt(bool bAddLeft, TreeNode141540970* pWhere, void* pValue)
{
    if (0x3FFFFFFFFFFFFFEull <= nSize)
        _Xlength_error("map/set<T> too long");
    TreeNode141540970* pNew = sub_000000014153FBD0(pValue);
    ++nSize;
    pNew->pParent = pWhere;
    if (pWhere == pHead)
    {
        pHead->pParent = pNew;
        pHead->pLeft = pNew;
        pHead->pRight = pNew;
    }
    else if (bAddLeft)
    {
        pWhere->pLeft = pNew;
        if (pWhere == pHead->pLeft)
            pHead->pLeft = pNew;
    }
    else
    {
        pWhere->pRight = pNew;
        if (pWhere == pHead->pRight)
            pHead->pRight = pNew;
    }
    for (TreeNode141540970* pNode = pNew; pNode->pParent->nColor == 0;)
    {
        if (pNode->pParent == pNode->pParent->pParent->pLeft)
        {
            TreeNode141540970* const pSibling = pNode->pParent->pParent->pRight;
            if (pSibling->nColor == 0)
            {
                pNode->pParent->nColor = 1;
                pSibling->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                pNode = pNode->pParent->pParent;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft(pNode);
                }
                pNode->pParent->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                RotateRight(pNode->pParent->pParent);
            }
        }
        else
        {
            TreeNode141540970* const pSibling = pNode->pParent->pParent->pLeft;
            if (pSibling->nColor == 0)
            {
                pNode->pParent->nColor = 1;
                pSibling->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                pNode = pNode->pParent->pParent;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    Rrotate(pNode);
                }
                pNode->pParent->nColor = 1;
                pNode->pParent->pParent->nColor = 0;
                RotateLeft(pNode->pParent->pParent);
            }
        }
    }
    pHead->pParent->nColor = 1;
    return Iterator_14153FC30(pNew);
}
