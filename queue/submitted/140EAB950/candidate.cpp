union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
union __declspec(intrin_type) __declspec(align(8)) __m64 { unsigned long long m64_u64; float m64_f32[2]; };
extern "C" __m128 _mm_setzero_ps(void);
extern "C" __m128 _mm_loadl_pi(__m128 tHigh, __m64 const* pLow);
extern "C" __m128 _mm_movelh_ps(__m128 tA, __m128 tB);

void sub_0000000140EA9000(void* pImage, unsigned char* pRow, void* pSource, void* pPalette);   // 0x0000000140EA9000
void sub_0000000140EA92E0(void* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat, __m128* pFirst);   // 0x0000000140EA92E0

inline void ConvertRowSlow_140EAB950(unsigned char* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    __m128 tPixel = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)(nSourceFormat == 0 ? pSource : pPalette));
    __m128 tFirst = _mm_movelh_ps(tPixel, tPixel);
    sub_0000000140EA92E0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat, &tFirst);
}

// Converts one row of 8-byte pixels, taking the fast path when both formats are the same 8-byte format; otherwise
// passes the first pixel (from the palette, or from the source when there is no source format) repeated twice.
// 0x0000000140EAB950
void sub_0000000140EAB950(unsigned char* pImage, unsigned int nRow, unsigned int nPitch, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    unsigned char* pRow = pImage + nRow * nPitch;
    if (nSourceFormat == 8 && nDestFormat == nSourceFormat)
    {
        sub_0000000140EA9000(pImage, pRow, pSource, pPalette);
        return;
    }
    ConvertRowSlow_140EAB950(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat);
}
