typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
extern const void* g_0000000141645B80[];   // 0x0000000141645B80

inline void FreeBlock_1402D9820(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}

struct Object_1402D9820
{
    const void* pVtbl;                      // 0x00
};

// Scalar deleting destructor: resets the vtable, then frees (bit 0) through the sized delete (bit 2) or the block free.
// 0x00000001402D9820
Object_1402D9820* sub_00000001402D9820(Object_1402D9820* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (const char*)g_0000000141645B80;
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            FreeBlock_1402D9820(pThis);
        else
            sub_0000000140063C80(pThis, 8);
    }
    return pThis;
}
