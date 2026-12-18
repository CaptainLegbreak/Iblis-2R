struct sub_00000001411D3590_Buffer
{
    void* pData;                                     // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
};

typedef void (*sub_00000001411D3590_FreeFunc)(void* pMemory);
extern sub_00000001411D3590_FreeFunc g_00000001428867E8;   // 0x00000001428867E8

// 0x00000001411D3590
void sub_00000001411D3590(sub_00000001411D3590_Buffer* pBuffer)
{
    g_00000001428867E8(pBuffer->pData);
    pBuffer->pData = nullptr;
    pBuffer->pCapacity = nullptr;
    pBuffer->pEnd = nullptr;
}
