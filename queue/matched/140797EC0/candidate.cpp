typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

struct Buffer_140797EC0
{
    char pad0[0x8];         // 0x00
    void* pData;            // 0x08
    int nSize;              // 0x10
    int nCapacity;          // 0x14
};

// 0x0000000140797EC0
void sub_0000000140797EC0(Buffer_140797EC0* pBuffer)
{
    void* pData = pBuffer->pData;
    if (pData)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pData, 0);
        }
        else
        {
            sub_0000000140771F10(pData, 0);
        }
    }
    pBuffer->pData = nullptr;
    pBuffer->nCapacity = 0;
}
