template <class T> inline const T& Min_140DB0D70(const T& a, const T& b) { return b < a ? b : a; }
template <class T> inline const T& Max_140DB0D70(const T& a, const T& b) { return a < b ? b : a; }

struct Layout_140DB0D70 {
    unsigned char pad00[0x24];
    unsigned short nSpan;     // 0x24
    unsigned short nShift;    // 0x26
    unsigned short nStep;     // 0x28
};

// Picks the power-of-two step (1 to 2^15) that splits nCount into at most 16 pieces with the smallest last piece,
// and stores the step, its shift and fifteen steps; counts under 6 store shift 15 and zero for the others.
// 0x0000000140DB0D70
void sub_0000000140DB0D70(Layout_140DB0D70* pLayout, unsigned int nCount)
{
    unsigned short nSpan;
    unsigned short nShift;
    unsigned short nStep;
    if (nCount < 6)
    {
        nShift = 15;
        nStep = 0;
        nSpan = 0;
    }
    else
    {
        nStep = 1;
        unsigned int nBest = 0xffffffff;
        unsigned int nBestShift = 0;
        unsigned int nSize = nStep;
        for (unsigned int i = 0; i < 16; ++i)
        {
            unsigned int nPieces = Min_140DB0D70((nCount - 1 + nSize) / nSize, 16u);
            unsigned int nLast = Max_140DB0D70(nSize, nCount - (nPieces - 1) * nSize);
            unsigned int nPrev = nBest;
            nBest = Min_140DB0D70(nLast, nBest);
            if (nLast < nPrev)
                nBestShift = i;
            if (nSize > nCount)
                break;
            nSize = (nSize << 1) | (nSize >> 31);
        }
        nShift = (unsigned short)nBestShift;
        nStep <<= nBestShift;
        nSpan = nStep * 15;
    }
    pLayout->nStep = nStep;
    pLayout->nShift = nShift;
    pLayout->nSpan = nSpan;
}
