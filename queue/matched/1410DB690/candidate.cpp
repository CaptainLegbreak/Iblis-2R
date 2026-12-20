// Remaps the colour nibbles of 4-bit-per-channel pixels (two bytes each) through a 256-entry curve, keeping the
// high nibble of the second byte (alpha): each 4-bit value v becomes (curve[v * 17] + 3) >> 4.
// 0x00000001410DB690
void sub_00000001410DB690(const unsigned char* pSrc, unsigned char* pDst, unsigned int nBytes, const unsigned char* pCurve)
{
    unsigned char aMap[16];
    for (unsigned int i = 0; i < 16; ++i)
    {
        unsigned char n = (unsigned char)i;
        aMap[i] = (unsigned char)((pCurve[(unsigned char)(n << 4) | n] + 3) >> 4);
    }
    unsigned char* pEnd = pDst + nBytes;
    for (; pDst < pEnd; pDst += 2, pSrc += 2)
    {
        unsigned char nFirst = pSrc[0];
        unsigned char nSecond = pSrc[1];
        pDst[0] = (unsigned char)((aMap[nFirst >> 4] << 4) | aMap[nFirst & 0xF]);
        pDst[1] = (unsigned char)((nSecond & 0xF0) | aMap[nSecond & 0xF]);
    }
}
