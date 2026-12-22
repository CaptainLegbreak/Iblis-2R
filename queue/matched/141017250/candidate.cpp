typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_setzero_ps();
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);

struct StridedArray_141017250
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// 0x0000000141017250
void sub_0000000141017250(StridedArray_141017250* pArray)
{
    if (!pArray->pData || !pArray->nCount)
        return;

    if (pArray->nStride != sizeof(__m128))
    {
        for (unsigned int i = 0; i < pArray->nCount; ++i)
        {
            _mm_storeu_ps((float*)(pArray->pData + i * pArray->nStride), _mm_setzero_ps());
        }
    }
    else
    {
        memset(pArray->pData, 0, pArray->nCount * 16);
    }
}
