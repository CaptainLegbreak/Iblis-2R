// Tears down the object's two parts and frees the object itself, unless it is the shared empty one.
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block

inline void FreeBlock_0000000140A69370(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}

struct Object_0000000140A69370
{
    void* pFirst;   // 0x00
    char tSecond[0x08];   // 0x08
};

void sub_0000000140A835F0(void* pFirst);   // 0x0000000140A835F0
struct Object_0000000140A61710;
void sub_0000000140A61710(Object_0000000140A61710* pThis);   // 0x0000000140A61710

// 0x0000000140A69370
Object_0000000140A69370* sub_0000000140A69370(Object_0000000140A69370* pThis)
{
    sub_0000000140A835F0(pThis->pFirst);
    sub_0000000140A61710((Object_0000000140A61710*)&pThis->tSecond);
    FreeBlock_0000000140A69370(pThis);
    return pThis;
}
