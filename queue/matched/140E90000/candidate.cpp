typedef void (*Free_00000001405A5060)(void* p, void* pContext);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_0000000140771F10(void* p, void* pContext); // 0x0000000140771F10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Buffer_140E90000 { void* pData; unsigned int nCount; };

// 0x0000000140E90000
void sub_0000000140E90000(Buffer_140E90000* pBuffer)
{
    if (pBuffer->nCount * 16 > 0x40000 && pBuffer->pData)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBuffer->pData, nullptr);
        else
            sub_0000000140771F10(pBuffer->pData, nullptr);
    }
}
