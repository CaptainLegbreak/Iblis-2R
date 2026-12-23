typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

struct Buffer_140808FE0
{
    char pad0[0x8];         // 0x00
    void* pData;            // 0x08
    int nSize;              // 0x10
    int nCapacity;          // 0x14
};

// 0x0000000140808FE0
void sub_0000000140808FE0(Buffer_140808FE0* pBuffer)
{
    void* pData = pBuffer->pData;
    if (pData)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pData, 0);
        }
        else
        {
            sub_00000001407E3030(pData, 0);
        }
    }
    pBuffer->pData = nullptr;
    pBuffer->nCapacity = 0;
}
