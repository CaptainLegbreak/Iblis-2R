#include <xmmintrin.h>

void sub_0000000140E24D30(void* pImage, unsigned char* pRow, void* pSource, void* pPalette);   // 0x0000000140E24D30
void sub_0000000140E25010(void* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat, __m128* pFirst);   // 0x0000000140E25010

inline void ConvertRowSlow_140E277F0(unsigned char* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    __m128 tFirst = _mm_shuffle_ps(_mm_load_ss((const float*)(nSourceFormat == 0 ? pSource : pPalette)), _mm_load_ss((const float*)(nSourceFormat == 0 ? pSource : pPalette)), 0);
    sub_0000000140E25010(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat, &tFirst);
}

// Converts one row of pixels, taking the fast path when both formats are the same one-float format; otherwise passes
// a copy of the first pixel (from the palette, or from the source when there is no source format).
// 0x0000000140E277F0
void sub_0000000140E277F0(unsigned char* pImage, unsigned int nRow, unsigned int nPitch, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    unsigned char* pRow = pImage + nRow * nPitch;
    if (nSourceFormat == 4 && nDestFormat == nSourceFormat)
    {
        sub_0000000140E24D30(pImage, pRow, pSource, pPalette);
        return;
    }
    ConvertRowSlow_140E277F0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat);
}
