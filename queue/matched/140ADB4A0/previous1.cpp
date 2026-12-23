// Destroys an object: runs its cleanup, frees its owned block unless it is the shared empty one, then stores the base vtable.
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block
extern const void* g_0000000141772458[];   // 0x0000000141772458
extern const void* g_00000001417321E0[];   // 0x00000001417321E0

struct Object_0000000140ADB4A0
{
    const void* const* pVtbl;   // 0x00
    char unk0x08[0x08];
    void* pBlock;   // 0x10
};
void sub_0000000140ADB590(void* pThis);   // 0x0000000140ADB590

// 0x0000000140ADB4A0
void sub_0000000140ADB4A0(Object_0000000140ADB4A0* pThis)
{
    pThis->pVtbl = g_0000000141772458;
    sub_0000000140ADB590(pThis);
    void* pBlock = pThis->pBlock;
    if (pBlock != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pBlock);
        else
            sub_000000014157AA04(pBlock);
    }
    pThis->pBlock = 0;
    pThis->pVtbl = g_00000001417321E0;
}
