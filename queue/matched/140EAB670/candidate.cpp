union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
extern "C" __m128 _mm_xor_ps(__m128 a, __m128 b);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern const __m128 g_00000001416CEA70;   // 0x00000001416CEA70
// 0x0000000140EAB670
void sub_0000000140EAB670(char* pDst, int nDstStride, unsigned int nCount, const char* pSrc, int nSrcStride)
{
    if (nDstStride != 16 || nSrcStride != 16)
        return;
    __m128 tKey = g_00000001416CEA70;
    char* pLast = pDst - 16 + (nCount << 4);
    for (char* p = pDst; p <= pLast; p += 16)
        _mm_storeu_ps((float*)p, _mm_xor_ps(tKey, *(const __m128*)(pSrc + (p - pDst))));
}
