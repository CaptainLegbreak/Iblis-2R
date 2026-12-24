// Destroys an object: runs its cleanup, frees its owned block unless it is the shared empty one, then stores the base vtable.
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block
extern const void* g_0000000141685250[];   // 0x0000000141685250
extern const void* g_0000000141645B80[];   // 0x0000000141645B80

struct Object_0000000140A61710
{
    const void* const* pVtbl;   // 0x00
    char unk0x08[0x08];
    void* pBlock;   // 0x10
};
void sub_0000000140A61800(void* pThis);   // 0x0000000140A61800

// 0x0000000140A61710
void sub_0000000140A61710(Object_0000000140A61710* pThis)
{
    pThis->pVtbl = g_0000000141685250;
    sub_0000000140A61800(pThis);
    void* pBlock = pThis->pBlock;
    if (pBlock != "")
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pBlock);
        else
            sub_00000001414E8158(pBlock);
    }
    pThis->pBlock = 0;
    pThis->pVtbl = g_0000000141645B80;
}
