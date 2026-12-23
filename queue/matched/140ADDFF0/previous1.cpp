// Destructor: frees the owned block unless it is the shared empty sentinel, then drops to the base vtable.
typedef void (*FreeFn140ADDFF0)(void* pContext, void* pBlock);
extern FreeFn140ADDFF0 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block
extern char g_00000001417724C8[];   // 0x00000001417724C8
extern char g_00000001417321E0[];   // 0x00000001417321E0

struct Object_140ADDFF0
{
    void** pVtbl;   // 0x00
    char unk0x08[0x10];
    void* pBlock;   // 0x18
};

// 0x0000000140ADDFF0
void sub_0000000140ADDFF0(Object_140ADDFF0* pThis)
{
    pThis->pVtbl = (void**)g_00000001417724C8;
    void* pBlock = pThis->pBlock;
    if (pBlock != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pBlock);
        else
            sub_000000014157AA04(pBlock);
    }
    pThis->pBlock = 0;
    pThis->pVtbl = (void**)g_00000001417321E0;
}
