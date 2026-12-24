// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140EE73C0
{
    char pad00[0x10];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};

struct FormatInfo_140EE7300;
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390

struct Surface_140EE73C0
{
    unsigned char* pData;                   // 0x00
    char pad08[4];
    unsigned int nPitch;                    // 0x0C
    int nFormat;                            // 0x10
};

// Converts rows of floats from one surface to ints (truncated) in another, as many per row as the smaller format holds.
// 0x0000000140EE73C0
void sub_0000000140EE73C0(Surface_140EE73C0* pFrom, Surface_140EE73C0* pTo, unsigned int nRows)
{
    unsigned int nDwords = ((FormatInfo_140EE73C0*)((FormatInfo_140EE7300*)g_0000000141579390))[pFrom->nFormat + 1].nRank < ((FormatInfo_140EE73C0*)((FormatInfo_140EE7300*)g_0000000141579390))[pTo->nFormat + 1].nRank
        ? ((FormatInfo_140EE73C0*)((FormatInfo_140EE7300*)g_0000000141579390))[pFrom->nFormat + 1].nRowDwords
        : ((FormatInfo_140EE73C0*)((FormatInfo_140EE7300*)g_0000000141579390))[pTo->nFormat + 1].nRowDwords;
    unsigned int nToPitch = pTo->nPitch;
    unsigned int nFromPitch = pFrom->nPitch;
    unsigned char* pSrc = pFrom->pData;
    unsigned char* pDst = pTo->pData;
    if (nToPitch)
    {
        unsigned char* pEnd = pDst + nToPitch * nRows;
        for (; pDst < pEnd; pSrc += nFromPitch, pDst += nToPitch)
        {
            for (unsigned int i = 0; i < nDwords; ++i)
                *(int*)(pDst + (unsigned long long)i * 4) = (int)*(const float*)(pSrc + (unsigned long long)i * 4);
        }
    }
}
