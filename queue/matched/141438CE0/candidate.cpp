typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void free();   // 0x000000014157AA04

inline void FreeBlock_141438CE0(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        ((void (*)(void*))free)(pBlock);
}

struct Node_141438CE0
{
    void* pData;                            // 0x00
    Node_141438CE0* pNext;                  // 0x08
    char pad10[8];
    bool bOwned;                            // 0x18
};
struct List_141438CE0
{
    void* p00;
    Node_141438CE0* pFirst;                 // 0x08
};

// Frees a list, its nodes and the data they own.
// 0x0000000141438CE0
void sub_0000000141438CE0(List_141438CE0* pList)
{
    if (!pList)
        return;
    Node_141438CE0* pNode = pList->pFirst;
    while (pNode)
    {
        Node_141438CE0* pNext = pNode->pNext;
        if (pNode->bOwned)
            FreeBlock_141438CE0(pNode->pData);
        FreeBlock_141438CE0(pNode);
        pNode = pNext;
    }
    FreeBlock_141438CE0(pList);
}
