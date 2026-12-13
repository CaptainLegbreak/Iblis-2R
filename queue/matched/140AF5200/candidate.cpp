// Releases the owned buffer (unless it is the shared empty one) and resets the buffer, its end and its count.
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block

struct Object_0000000140AF5200
{
    char unk0x000[0x178];
    int nCount;   // 0x178
    char unk0x17C[0x04];
    void* pBuffer;   // 0x180
    void* pEnd;   // 0x188
};

// 0x0000000140AF5200
void sub_0000000140AF5200(Object_0000000140AF5200* pThis)
{
    void* pBuffer = pThis->pBuffer;
    if (pBuffer && pBuffer != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pBuffer);
        else
            sub_000000014157AA04(pBuffer);
    }
    pThis->pBuffer = 0;
    pThis->pEnd = 0;
    pThis->nCount = 0;
}
