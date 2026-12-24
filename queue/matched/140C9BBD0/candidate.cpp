struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_0000000140C9BBD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_0000000140C9BBD0
{
    void* unk0x00;
    void* pKey;                             // 0x08
    Node_0000000140C9BBD0* pNext;           // 0x10
    char unk0x18[0x70 - 0x18];
    void* pChildren;                        // 0x70
};

struct List_0000000140C9BBD0
{
    Node_0000000140C9BBD0* pHead;           // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    void* unk0x18;
    long long nCount;                       // 0x20
};

void sub_0000000140C723B0(List_0000000140C9BBD0* pList, void* pKey);   // 0x0000000140C723B0
struct Tree_140C72420;
struct TreeNode_140C72420;
void sub_0000000140C72420(Tree_140C72420* pTree, TreeNode_140C72420* pNode);   // 0x0000000140C72420

// Frees every node (unlinking its key and its children first) and resets the list to empty.
// 0x0000000140C9BBD0
void sub_0000000140C9BBD0(List_0000000140C9BBD0* pList)
{
    Node_0000000140C9BBD0* pNode = pList->pHead;
    while (pNode)
    {
        sub_0000000140C723B0(pList, pNode->pKey);
        Node_0000000140C9BBD0* pNext = pNode->pNext;
        sub_0000000140C72420((Tree_140C72420*)&pNode->pChildren, (TreeNode_140C72420*)pNode->pChildren);
        ((Allocator_0000000140C9BBD0*)sub_0000000140B3AC60())->Free(pNode);
        pNode = pNext;
    }
    pList->pFirst = pList;
    pList->pHead = nullptr;
    pList->nCount = 0;
    pList->pLast = pList;
}
