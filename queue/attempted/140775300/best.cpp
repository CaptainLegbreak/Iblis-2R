// Fills the table of which surface format can be copied to which: the same format or an unknown one always; otherwise the
// row sizes must agree (or the source's be one dword), both kinds be of the 32-bit colour group in rising order, and
// neither be format 13.
struct Format_140775300
{
    int nFormat;                            // 0x00
    int n04;                                // 0x04
    const char* pName;                      // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
};
extern const Format_140775300 g_0000000141579088[];   // 0x0000000141579088
struct FormatInfo_140EE7300
{
    unsigned int nKind;                     // 0x00
    char pad04[8];
    int n0C;                                // 0x0C
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390
extern bool g_0000000141CF8070[26 * 26];   // 0x0000000141CF8070

static __forceinline bool IsColour(int n)
{
    return n == 1 || n == 25 || n == 31;
}
static __forceinline bool CanCopy(int nFrom, int nTo)
{
    const long long nFromInfo = (long long)g_0000000141579088[(int)nFrom].nFormat + 1;
    const long long nToInfo = (long long)g_0000000141579088[(int)nTo].nFormat + 1;
    if (nFrom == nTo || nFrom == 0 || nTo == 0)
        return true;
    if (g_0000000141579390[nFromInfo].nRowDwords != 1 && g_0000000141579390[nFromInfo].nRowDwords != g_0000000141579390[nToInfo].nRowDwords)
        return false;
    if (!IsColour(g_0000000141579390[nFromInfo].n0C) || !IsColour(g_0000000141579390[nToInfo].n0C))
        return false;
    if (nFrom == 13 || nTo == 13)
        return false;
    return g_0000000141579390[nFromInfo].n0C <= g_0000000141579390[nToInfo].n0C;
}

// 0x0000000140775300
bool sub_0000000140775300()
{
    for (int i = 0; i < 26; ++i)
    {
        for (int j = 0; j < 26; ++j)
        {
            bool& b = g_0000000141CF8070[(int)(i * 26 + j)];
            b = false;
            if (CanCopy(i, j))
                b = true;
        }
    }
    return true;
}
