// Releases the owned buffer (unless it is the shared empty one) and resets the buffer, its end and its count.
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block

struct Object_0000000140A7B470
{
    char unk0x000[0x178];
    int nCount;   // 0x178
    char unk0x17C[0x04];
    void* pBuffer;   // 0x180
    void* pEnd;   // 0x188
};

// 0x0000000140A7B470
void sub_0000000140A7B470(Object_0000000140A7B470* pThis)
{
    void* pBuffer = pThis->pBuffer;
    if (pBuffer && pBuffer != "")
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pBuffer);
        else
            sub_00000001414E8158(pBuffer);
    }
    pThis->pBuffer = 0;
    pThis->pEnd = 0;
    pThis->nCount = 0;
}
