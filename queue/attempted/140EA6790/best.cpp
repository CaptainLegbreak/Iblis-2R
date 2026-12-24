#include <emmintrin.h>

extern const __m128 g_00000001416C2740;   // 0x00000001416C2740
extern const __m128 g_00000001416C2760;   // 0x00000001416C2760

struct Image_140EA6790
{
    unsigned char* pData;       // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Filler_140EA6790
{
    void sub_0000000140EA6790(Image_140EA6790* pImage, bool bFlip);
};

// Fills the image with a repeating four-texel pattern of 16-bit pairs (0 or 0x7FFF), in one of two orders.
// 0x0000000140EA6790
void Filler_140EA6790::sub_0000000140EA6790(Image_140EA6790* pImage, bool bFlip)
{
    unsigned int nStride = pImage->nStride;
    if (nStride == 4)
    {
        __m128 vPattern = _mm_loadu_ps((const float*)(bFlip ? &g_00000001416C2740 : &g_00000001416C2760));
        unsigned char* p = pImage->pData;
        unsigned char* pEnd = p + pImage->nCount * 4ull;
        for (; p <= pEnd - 0x40; p += 0x40)
        {
            _mm_storeu_ps((float*)p, vPattern);
            _mm_storeu_ps((float*)(p + 0x10), vPattern);
            _mm_storeu_ps((float*)(p + 0x20), vPattern);
            _mm_storeu_ps((float*)(p + 0x30), vPattern);
        }
        for (; p < pEnd; p += 0x10)
            _mm_storeu_ps((float*)p, vPattern);
        return;
    }
    unsigned char* p = pImage->pData;
    unsigned char* pEnd = p + nStride * pImage->nCount;
    unsigned int n3 = bFlip ? 0x7FFF0000 : 0;
    unsigned int n2 = bFlip ? 0x7FFF7FFF : 0x7FFF;
    unsigned int n1 = bFlip ? 0x7FFF : 0x7FFF7FFF;
    unsigned int n0 = bFlip ? 0 : 0x7FFF0000;
    while (p < pEnd)
    {
        *(unsigned int*)p = n0;
        p += nStride;
        *(unsigned int*)p = n1;
        p += nStride;
        *(unsigned int*)p = n2;
        p += nStride;
        *(unsigned int*)p = n3;
        p += nStride;
    }
}
