// Frees the subtree under this node: each node's own subtree first, then its children, then the node, walking down the next links.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_0000000140D1E7E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_0000000140D1E7E0
{
    void* unk0x00;
    void* pKey;                             // 0x08
    Node_0000000140D1E7E0* pNext;           // 0x10
    char unk0x18[0x70 - 0x18];
    void* pChildren;                        // 0x70
};

struct List_0000000140D1E7E0
{
    Node_0000000140D1E7E0* pHead;           // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    void* unk0x18;
    long long nCount;                       // 0x20
};

struct Tree_140CF2D80;
struct TreeNode_140CF2D80;
void sub_0000000140CF2D80(Tree_140CF2D80* pTree, TreeNode_140CF2D80* pNode);   // 0x0000000140CF2D80

// 0x0000000140CF2D10
void sub_0000000140CF2D10(List_0000000140D1E7E0* pList, void* pKey)
{
    Node_0000000140D1E7E0* pNode = (Node_0000000140D1E7E0*)pKey;
    while (pNode)
    {
        sub_0000000140CF2D10(pList, pNode->pKey);
        Node_0000000140D1E7E0* pNext = pNode->pNext;
        sub_0000000140CF2D80((Tree_140CF2D80*)&pNode->pChildren, (TreeNode_140CF2D80*)pNode->pChildren);
        ((Allocator_0000000140D1E7E0*)sub_0000000140BB4BD0())->Free(pNode);
        pNode = pNext;
    }
}
