struct Bitmap_140D81AC0
{
    unsigned char* pBits;   // 0x00
    char pad08[0x10];
    int nBits;              // 0x18
};

// Finds nCount consecutive clear bits from nStart (stopping at nEnd or the bitmap's size), skipping fully set 32-bit
// words; returns the first bit of the run, or -1.
// 0x0000000140D81AC0
int sub_0000000140D81AC0(Bitmap_140D81AC0* pThis, int nBit, int nEnd, int nCount)
{ int l_nBit = nBit;
    int nMask = 1 << (l_nBit & 7);
    int nRun = 0;
    if (nCount > 0)
    {
    long long nByte = (long long)l_nBit >> 3;
    do
    {
        if (l_nBit >= nEnd || l_nBit >= pThis->nBits)
            break;
        unsigned char* pBits = pThis->pBits;
        if ((pBits[nByte] & nMask) || ((l_nBit & 0x1F) == 0 && *(int*)&pBits[nByte] == -1))
            nRun = 0;
        else
            nRun++;
        if ((l_nBit & 0x1F) == 0 && *(int*)&pBits[nByte] == -1)
        {
            nByte += 4;
            l_nBit += 32;
        }
        else
        {
            l_nBit++;
            nMask += nMask;
            if (!(l_nBit & 7))
            {
                nMask = 1;
                nByte++;
            }
        }
    } while (nRun < nCount);
    }
    if (nRun == nCount)
        return l_nBit - nCount;
    return -1;
}
