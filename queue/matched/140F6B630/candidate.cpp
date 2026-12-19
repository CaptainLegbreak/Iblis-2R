// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140F6B630
{
    char pad00[0x10];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};

extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130

struct Surface_140F6B630
{
    unsigned char* pData;                   // 0x00
    char pad08[4];
    unsigned int nPitch;                    // 0x0C
    int nFormat;                            // 0x10
};

// Copies rows from one surface to another, as many dwords per row as the smaller format holds.
// 0x0000000140F6B630
void sub_0000000140F6B630(Surface_140F6B630* pFrom, Surface_140F6B630* pTo, unsigned int nRows)
{
    unsigned int nDwords = g_000000014165B130[pFrom->nFormat + 1].nRank < g_000000014165B130[pTo->nFormat + 1].nRank
        ? g_000000014165B130[pFrom->nFormat + 1].nRowDwords
        : g_000000014165B130[pTo->nFormat + 1].nRowDwords;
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
