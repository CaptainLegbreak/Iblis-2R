typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void free();   // 0x00000001414E8158

inline void FreeBlock_1413A9EB0(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        ((void (*)(void*))free)(pBlock);
}

struct Node_1413A9EB0
{
    void* pData;                            // 0x00
    Node_1413A9EB0* pNext;                  // 0x08
    char pad10[8];
    bool bOwned;                            // 0x18
};
struct List_1413A9EB0
{
    void* p00;
    Node_1413A9EB0* pFirst;                 // 0x08
};

// Frees a list, its nodes and the data they own.
// 0x00000001413A9EB0
void sub_00000001413A9EB0(List_1413A9EB0* pList)
{
    if (!pList)
        return;
    Node_1413A9EB0* pNode = pList->pFirst;
    while (pNode)
    {
        Node_1413A9EB0* pNext = pNode->pNext;
        if (pNode->bOwned)
            FreeBlock_1413A9EB0(pNode->pData);
        FreeBlock_1413A9EB0(pNode);
        pNode = pNext;
    }
    FreeBlock_1413A9EB0(pList);
}
