union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };

void sub_0000000140EA9000(void* pImage, unsigned char* pRow, void* pSource, void* pPalette);   // 0x0000000140EA9000
void sub_0000000140EA92E0(void* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat, __m128* pFirst);   // 0x0000000140EA92E0

inline void Splat_140EABAC0(__m128& t, float f)
{
    t.m128_f32[0] = f;
    t.m128_f32[1] = f;
    t.m128_f32[2] = f;
    t.m128_f32[3] = f;
}

inline void ConvertRowSlow_140EABAC0(unsigned char* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    __m128 tFirst;
    Splat_140EABAC0(tFirst, *(const float*)(nSourceFormat == 0 ? pSource : pPalette));
    sub_0000000140EA92E0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat, &tFirst);
}

// Converts one row of pixels, taking the fast path when both formats are the same 4-byte format; otherwise passes
// the first float component splatted to four lanes (from the palette, or from the source when there is no source format).
// 0x0000000140EABAC0
void sub_0000000140EABAC0(unsigned char* pImage, unsigned int nRow, unsigned int nPitch, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    unsigned char* pRow = pImage + nRow * nPitch;
    if (nSourceFormat == 4 && nDestFormat == nSourceFormat)
    {
        sub_0000000140EA9000(pImage, pRow, pSource, pPalette);
        return;
    }
    ConvertRowSlow_140EABAC0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat);
}
