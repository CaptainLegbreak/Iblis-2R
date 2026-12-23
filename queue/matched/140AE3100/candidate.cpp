// Tears down the object's two parts and frees the object itself, unless it is the shared empty one.
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block

inline void FreeBlock_0000000140AE3100(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        sub_000000014157AA04(pBlock);
}

struct Object_0000000140AE3100
{
    void* pFirst;   // 0x00
    char tSecond[0x08];   // 0x08
};

void sub_0000000140AFD380(void* pFirst);   // 0x0000000140AFD380
struct Object_0000000140ADB4A0;
void sub_0000000140ADB4A0(Object_0000000140ADB4A0* pThis);   // 0x0000000140ADB4A0

// 0x0000000140AE3100
Object_0000000140AE3100* sub_0000000140AE3100(Object_0000000140AE3100* pThis)
{
    sub_0000000140AFD380(pThis->pFirst);
    sub_0000000140ADB4A0((Object_0000000140ADB4A0*)&pThis->tSecond);
    FreeBlock_0000000140AE3100(pThis);
    return pThis;
}
