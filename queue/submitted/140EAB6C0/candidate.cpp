union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };

void sub_0000000140EA9000(void* pImage, unsigned char* pRow, void* pSource, void* pPalette);   // 0x0000000140EA9000
void sub_0000000140EA92E0(void* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat, __m128* pFirst);   // 0x0000000140EA92E0

inline void ConvertRowSlow_140EAB6C0(unsigned char* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    __m128 tFirst = *(const __m128*)(nSourceFormat == 0 ? pSource : pPalette);
    sub_0000000140EA92E0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat, &tFirst);
}

// Converts one row of pixels, taking the fast path when both formats are the same 16-byte format; otherwise passes
// a copy of the first pixel (from the palette, or from the source when there is no source format).
// 0x0000000140EAB6C0
void sub_0000000140EAB6C0(unsigned char* pImage, unsigned int nRow, unsigned int nPitch, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    unsigned char* pRow = pImage + nRow * nPitch;
    if (nSourceFormat == 16 && nDestFormat == nSourceFormat)
    {
        sub_0000000140EA9000(pImage, pRow, pSource, pPalette);
        return;
    }
    ConvertRowSlow_140EAB6C0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat);
}
