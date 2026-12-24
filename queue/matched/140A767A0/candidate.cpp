typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the callee frees the block it is given (rcx holds the block at the call); the void() declaration elsewhere drops it

struct Object_140A767A0
{
    char aUnknown00[0x34];
    int nSize;          // 0x34
    void* pBlock;       // 0x38
};

// 0x0000000140A767A0
void sub_0000000140A767A0(Object_140A767A0* pThis)
{
    void* pBlock = pThis->pBlock;
    if (!pBlock)
        return;
    if (pBlock != "")
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pBlock);
        else
            sub_00000001414E8158(pBlock);
    }
    pThis->pBlock = nullptr;
    pThis->nSize = 0;
}
