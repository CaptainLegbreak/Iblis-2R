typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct sub_0000000140B97570_Node
{
    char aUnk00[0x28];
    sub_0000000140B97570_Node* pNext;       // 0x28
};

struct sub_0000000140B97570_List
{
    sub_0000000140B97570_Node* pHead;
    char aUnk08[8];
    int nRefCount;                          // 0x10
};

// 0x0000000140B97570
void sub_0000000140B97570(sub_0000000140B97570_List* pList)
{
    if (--pList->nRefCount != 0)
        return;
    sub_0000000140B97570_Node* pNode = pList->pHead;
    while (pNode)
    {
        sub_0000000140B97570_Node* pNext = pNode->pNext;
        gpfn_0000000141997548(pNode);
        pNode = pNext;
    }
    gpfn_0000000141997548(pList);
}
