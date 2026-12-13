typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs this caller passes the block and its size (sized delete)
extern const char g_00000001417321F0[];   // 0x00000001417321F0

inline void FreeBlock_140326D80(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        sub_000000014157AA04(pBlock);
}

struct Object_140326D80
{
    const void* pVtbl;                      // 0x00
};

// Scalar deleting destructor: resets the vtable, then frees (bit 0) through the sized delete (bit 2) or the block free.
// 0x0000000140326D80
Object_140326D80* sub_0000000140326D80(Object_140326D80* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417321F0;
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            FreeBlock_140326D80(pThis);
        else
            sub_000000014005F410(pThis, 0x10);
    }
    return pThis;
}
