// Clears every element of a strided buffer to zero.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Buffer_140FF7C50
{
    unsigned char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// 0x0000000140FF7C50
void sub_0000000140FF7C50(void* pContext, void* pFormat, void* pOptions, Buffer_140FF7C50* pBuffer)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]()
    {
        if (pBuffer->nStride == 4)
        {
            memset(pBuffer->pData, 0, pBuffer->nCount * 4);
            return;
        }
        for (unsigned int i = 0; i < pBuffer->nCount; i++)
            *(int*)(pBuffer->pData + i * pBuffer->nStride) = 0;
    }();
}
