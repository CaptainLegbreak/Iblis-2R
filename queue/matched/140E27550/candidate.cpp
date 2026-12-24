// Converts one row of pixels, taking the fast path when both formats are the same 12-byte format.
void sub_0000000140E24D30(void* pImage, unsigned char* pRow, void* pSource, void* pPalette);   // 0x0000000140E24D30
void sub_0000000140E254A0(void* pImage, unsigned char* pRow, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat);   // 0x0000000140E254A0

// 0x0000000140E27550
void sub_0000000140E27550(unsigned char* pImage, unsigned int nRow, unsigned int nPitch, void* pSource, int nSourceFormat, void* pPalette, int nDestFormat)
{
    unsigned char* pRow = pImage + nRow * nPitch;
    if (nSourceFormat == 12 && nDestFormat == nSourceFormat)
    {
        sub_0000000140E24D30(pImage, pRow, pSource, pPalette);
        return;
    }
    sub_0000000140E254A0(pImage, pRow, pSource, nSourceFormat, pPalette, nDestFormat);
}
