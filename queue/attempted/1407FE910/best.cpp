// Character classes (0x80 digit).
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530
const char* sub_00000001407F4750(const char* pText, const char* pEnd, int* pValue);   // 0x00000001407F4750

// A four-part version number packed into 32 bits: 3, 5, 6 and 18 bits.
struct Version_1407FE910
{
    unsigned int nPacked;                   // 0x00

    __forceinline explicit Version_1407FE910(unsigned int n) : nPacked(n) {}
};

static __forceinline const char* SkipDigits(const char* p)
{
    while (g_0000000141DE7530[(unsigned char)*p] & 0x80)
        ++p;
    return p;
}

// Reads "major.minor.build.revision" at the start of a text; the length is what it read, 0 when there is no version.
// 0x00000001407FE910
Version_1407FE910 sub_00000001407FE910(const char* pText, int* pLength)
{
    *pLength = 0;
    if (!pText)
        return Version_1407FE910(0);
    const char* pMajorEnd = SkipDigits(pText);
    if (*pMajorEnd != '.' || pText == pMajorEnd)
        return Version_1407FE910(0);
    const char* pMinor = pMajorEnd + 1;
    const char* pMinorEnd = SkipDigits(pMinor);
    if (*pMinorEnd != '.' || pMinor == pMinorEnd)
        return Version_1407FE910(0);
    const char* pBuild = pMinorEnd + 1;
    const char* pBuildEnd = SkipDigits(pBuild);
    if (*pBuildEnd != '.' || pBuild == pBuildEnd)
        return Version_1407FE910(0);
    const char* pRevision = pBuildEnd + 1;
    const char* pRevisionEnd = SkipDigits(pRevision);
    if (pRevision == pRevisionEnd)
        return Version_1407FE910(0);
    int nMajor = 0;
    sub_00000001407F4750(pText, pMajorEnd, &nMajor);
    int nMinor = 0;
    sub_00000001407F4750(pMinor, pMinorEnd, &nMinor);
    int nBuild = 0;
    sub_00000001407F4750(pBuild, pBuildEnd, &nBuild);
    int nRevision = 0;
    sub_00000001407F4750(pRevision, pRevisionEnd, &nRevision);
    if ((unsigned int)nMajor > 7 || (unsigned int)nMinor > 31 || (unsigned int)nBuild > 63 || (unsigned int)nRevision > 0x3FFFF)
        return Version_1407FE910(0);
    *pLength = (int)(pRevisionEnd - pText);
    return Version_1407FE910((((((nMajor << 5) | nMinor) << 6) | nBuild) << 18) | nRevision);
}
