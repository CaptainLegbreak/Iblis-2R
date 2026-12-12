extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
struct Buffer_1408DDC50 { void* vtbl; void* pData; unsigned int nSize; };

// 0x00000001408DDC50
void sub_00000001408DDC50(const Buffer_1408DDC50* pThis, Buffer_1408DDC50** ppDest)
{
    memcpy((*ppDest)->pData, pThis->pData, pThis->nSize);
}
