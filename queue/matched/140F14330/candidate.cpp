typedef void (*Free_140F14330)(void* p, void* pContext);
extern Free_140F14330 g_0000000141DE7278; // 0x0000000141DE7278
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_00000001407E3030(void* p, void* pContext); // 0x00000001407E3030
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Buffer_140F14330 { void* pData; unsigned int nCount; };

// 0x0000000140F14330
void sub_0000000140F14330(Buffer_140F14330* pBuffer)
{
    if (pBuffer->nCount * 16 > 0x40000 && pBuffer->pData)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBuffer->pData, nullptr);
        else
            sub_00000001407E3030(pBuffer->pData, nullptr);
    }
}
