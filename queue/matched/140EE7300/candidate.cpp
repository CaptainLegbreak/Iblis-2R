// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140EE7300
{
    char pad00[0x10];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};

extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390

struct Surface_140EE7300
{
    unsigned char* pData;                   // 0x00
    char pad08[4];
    unsigned int nPitch;                    // 0x0C
    int nFormat;                            // 0x10
};

// Copies rows from one surface to another, as many dwords per row as the smaller format holds.
// 0x0000000140EE7300
void sub_0000000140EE7300(Surface_140EE7300* pFrom, Surface_140EE7300* pTo, unsigned int nRows)
{
    unsigned int nDwords = g_0000000141579390[pFrom->nFormat + 1].nRank < g_0000000141579390[pTo->nFormat + 1].nRank
        ? g_0000000141579390[pFrom->nFormat + 1].nRowDwords
        : g_0000000141579390[pTo->nFormat + 1].nRowDwords;
    unsigned int nToPitch = pTo->nPitch;
    unsigned int nFromPitch = pFrom->nPitch;
    unsigned char* pSrc = pFrom->pData;
    unsigned char* pDst = pTo->pData;
    if (nToPitch)
    {
        unsigned char* pEnd = pDst + nToPitch * nRows;
        for (; pDst < pEnd; pSrc += nFromPitch, pDst += nToPitch)
        {
            unsigned int* pOut = (unsigned int*)pDst;
            const unsigned int* pIn = (const unsigned int*)pSrc;
            for (unsigned int i = 0; i < nDwords; ++i)
                pOut[i] = pIn[i];
        }
    }
}
