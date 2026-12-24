// Frees the owned block when the object owns it, and forgets it.
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block

inline void FreeBlock_0000000140A65C60(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}

struct Object_0000000140A65C60
{
    char unk0x00[0x08];
    unsigned char nFlags;   // 0x08
    char unk0x09[0x3F];
    void* pBlock;   // 0x48
};

// 0x0000000140A65C60
void sub_0000000140A65C60(Object_0000000140A65C60* pThis)
{
    if (pThis->nFlags & 0x20)
    {
        FreeBlock_0000000140A65C60(pThis->pBlock);
        pThis->pBlock = 0;
    }
}
