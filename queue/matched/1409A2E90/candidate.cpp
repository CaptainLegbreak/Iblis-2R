// A bitmap of used slots.
struct Bitmap_1409A2E90
{
    unsigned char* pBits;                   // 0x00
    unsigned int nBits;                     // 0x08
};

// Finds a run of nCount free slots, marks them used and returns the first; ~0 if there is no room.
// 0x00000001409A2E90
unsigned int sub_00000001409A2E90(Bitmap_1409A2E90* pThis, unsigned int nCount)
{
    unsigned int nStart = 0;
    while (nStart + nCount < pThis->nBits)
    {
        unsigned int nFree = 0;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            unsigned int nBit = nStart + i;
            if (pThis->pBits[nBit >> 3] & (1 << (nBit & 7)))
                break;
            ++nFree;
        }
        if (nFree == nCount)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                unsigned int nBit = nStart + i;
                pThis->pBits[nBit >> 3] |= 1 << (nBit & 7);
            }
            return nStart;
        }
        nStart += nFree + 1;
    }
    return 0xFFFFFFFF;
}
