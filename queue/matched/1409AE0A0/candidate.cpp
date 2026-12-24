struct Bitmap_00000001409AE0A0 { char pad0[0x78]; unsigned int nGranularity; char pad7C[0xC8 - 0x7C]; unsigned char* pBits; };

// 0x00000001409AE0A0
void sub_00000001409AE0A0(Bitmap_00000001409AE0A0* pBitmap, unsigned long long nOffset, unsigned int nCount)
{
    unsigned int nIndex = (unsigned int)nOffset / pBitmap->nGranularity;
    for (unsigned int i = 0; i < nCount; ++i, ++nIndex)
    {
        pBitmap->pBits[nIndex >> 3] &= ~(1 << (nIndex & 7));
    }
}
