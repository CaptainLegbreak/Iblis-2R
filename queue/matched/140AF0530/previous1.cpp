typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the callee frees the block it is given (rcx holds the block at the call); the void() declaration elsewhere drops it

struct Object_140AF0530
{
    char aUnknown00[0x34];
    int nSize;          // 0x34
    void* pBlock;       // 0x38
};

// 0x0000000140AF0530
void sub_0000000140AF0530(Object_140AF0530* pThis)
{
    void* pBlock = pThis->pBlock;
    if (!pBlock)
        return;
    if (pBlock != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pBlock);
        else
            sub_000000014157AA04(pBlock);
    }
    pThis->pBlock = nullptr;
    pThis->nSize = 0;
}
