typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct sub_0000000140B1D600_Node
{
    char aUnk00[0x28];
    sub_0000000140B1D600_Node* pNext;       // 0x28
};

struct sub_0000000140B1D600_List
{
    sub_0000000140B1D600_Node* pHead;
    char aUnk08[8];
    int nRefCount;                          // 0x10
};

// 0x0000000140B1D600
void sub_0000000140B1D600(sub_0000000140B1D600_List* pList)
{
    if (--pList->nRefCount != 0)
        return;
    sub_0000000140B1D600_Node* pNode = pList->pHead;
    while (pNode)
    {
        sub_0000000140B1D600_Node* pNext = pNode->pNext;
        gpfn_00000001418A86E8(pNode);
        pNode = pNext;
    }
    gpfn_00000001418A86E8(pList);
}
