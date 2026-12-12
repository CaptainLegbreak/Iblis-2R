struct Bitmap_0000000140A20CB0 { char pad0[0x78]; unsigned int nGranularity; char pad7C[0xC8 - 0x7C]; unsigned char* pBits; };

// 0x0000000140A20CB0
void sub_0000000140A20CB0(Bitmap_0000000140A20CB0* pBitmap, unsigned long long nOffset, unsigned int nCount)
{
    unsigned int nIndex = (unsigned int)nOffset / pBitmap->nGranularity;
    for (unsigned int i = 0; i < nCount; ++i, ++nIndex)
    {
        pBitmap->pBits[nIndex >> 3] &= ~(1 << (nIndex & 7));
    }
}
