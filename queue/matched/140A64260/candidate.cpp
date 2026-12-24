// Destructor: frees the owned block unless it is the shared empty sentinel, then drops to the base vtable.
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block
extern char g_00000001416852C0[];   // 0x00000001416852C0
extern const void* g_0000000141645B80[];   // 0x0000000141645B80

struct Object_140A64260
{
    void** pVtbl;   // 0x00
    char unk0x08[0x10];
    void* pBlock;   // 0x18
};

// 0x0000000140A64260
void sub_0000000140A64260(Object_140A64260* pThis)
{
    pThis->pVtbl = (void**)g_00000001416852C0;
    void* pBlock = pThis->pBlock;
    if (pBlock != "")
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pBlock);
        else
            sub_00000001414E8158(pBlock);
    }
    pThis->pBlock = 0;
    pThis->pVtbl = (void**)((char*)g_0000000141645B80);
}
