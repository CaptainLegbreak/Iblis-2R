union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
extern "C" __m128 _mm_xor_ps(__m128 a, __m128 b);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern const __m128 g_00000001416CEA70;   // 0x00000001416CEA70

// Negates nCount packed 1-float vectors from pSrc into pDst (both strides must be 4 bytes): four floats at a
// time with the sign mask, then the remaining floats one by one.
// 0x0000000140EAB9E0
void sub_0000000140EAB9E0(char* pDst, int nDstStride, unsigned int nCount, const char* pSrc, int nSrcStride)
{
    if (nDstStride != 4 || nSrcStride != 4)
        return;
    __m128 tKey = g_00000001416CEA70;
    float* pEnd = (float*)(pDst + (nCount << 2));
    float* p = (float*)pDst;
    const float* s = (const float*)pSrc;
    for (; p <= (float*)(pDst + (nCount << 2)) - 4; p += 4, s += 4)
        _mm_storeu_ps(p, _mm_xor_ps(tKey, *(const __m128*)s));
#pragma loop(no_vector)
    for (; p < pEnd; ++p, ++s)
        *p = -*s;
}
