// Frees the owned block when the object owns it, and forgets it.
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block

inline void FreeBlock_0000000140ADF9F0(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        sub_000000014157AA04(pBlock);
}

struct Object_0000000140ADF9F0
{
    char unk0x00[0x08];
    unsigned char nFlags;   // 0x08
    char unk0x09[0x3F];
    void* pBlock;   // 0x48
};

// 0x0000000140ADF9F0
void sub_0000000140ADF9F0(Object_0000000140ADF9F0* pThis)
{
    if (pThis->nFlags & 0x20)
    {
        FreeBlock_0000000140ADF9F0(pThis->pBlock);
        pThis->pBlock = 0;
    }
}
