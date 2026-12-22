// Decodes the alpha half of a block-compressed (DXT5/BC3) 4x4 block into the alpha bytes of 16 RGBA pixels: two
// endpoint values, six more interpolated between them (or four, plus 0 and 255), and a 3-bit index per pixel.
// 0x00000001410DBC70
void sub_00000001410DBC70(const unsigned char* pBlock, unsigned char* pPixels)
{ unsigned char*& l_pPixels = pPixels;
    unsigned char aAlpha[8];
    int a0 = pBlock[0];
    int a1 = pBlock[1];
    aAlpha[0] = (unsigned char)a0;
    aAlpha[1] = (unsigned char)a1;
    if (aAlpha[0] > aAlpha[1])
    {
        aAlpha[2] = (unsigned char)((6 * a0 + a1 + 3) / 7);
        aAlpha[3] = (unsigned char)((5 * a0 + 2 * a1 + 3) / 7);
        aAlpha[4] = (unsigned char)((4 * a0 + 3 * a1 + 3) / 7);
        aAlpha[5] = (unsigned char)((3 * a0 + 4 * a1 + 3) / 7);
        aAlpha[6] = (unsigned char)((2 * a0 + 5 * a1 + 3) / 7);
        aAlpha[7] = (unsigned char)((a0 + 6 * a1 + 3) / 7);
    }
    else
    {
        aAlpha[2] = (unsigned char)((4 * a0 + a1 + 2) / 5);
        aAlpha[3] = (unsigned char)((3 * a0 + 2 * a1 + 2) / 5);
        aAlpha[4] = (unsigned char)((2 * a0 + 3 * a1 + 2) / 5);
        aAlpha[5] = (unsigned char)((a0 + 4 * a1 + 2) / 5);
        aAlpha[6] = 0;
        aAlpha[7] = 255;
    }

    // The 48 index bits start at byte 2: the first dword holds ten 3-bit indices, the rest start 14 bits into the
    // dword at byte 4.
    unsigned int nBitsLow = *(const unsigned int*)(pBlock + 2);
    unsigned int nBitsHigh = *(const unsigned int*)(pBlock + 4) >> 14;
    for (unsigned long long i = 0; i < 10; ++i)
    {
        l_pPixels[i * 4 + 3] = aAlpha[nBitsLow & 7];
        nBitsLow >>= 3;
    }
    for (int i = 10; i < 16; ++i)
    {
        l_pPixels[i * 4 + 3] = aAlpha[nBitsHigh & 7];
        nBitsHigh >>= 3;
    }
}
