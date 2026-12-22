// Fills the table of which surface format can be copied to which: the same format or an unknown one always; otherwise the
// row sizes must agree (or the source's be one dword), both kinds be of the 32-bit colour group in rising order, and
// neither be format 13.
struct Format_1407E6420
{
    int nFormat;                            // 0x00
    int n04;                                // 0x04
    const char* pName;                      // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
};
extern const Format_1407E6420 g_000000014165AE28[];   // 0x000000014165AE28
struct FormatInfo_140F6B630
{
    unsigned int nKind;                     // 0x00
    char pad04[8];
    int n0C;                                // 0x0C
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130
extern bool g_0000000141DE7280[26 * 26];   // 0x0000000141DE7280

static __forceinline bool IsColour(int n)
{
    return n == 1 || n == 25 || n == 31;
}
static __forceinline bool CanCopy(int nFrom, int nTo)
{
    const long long nFromInfo = (long long)g_000000014165AE28[(int)nFrom].nFormat + 1;
    const long long nToInfo = (long long)g_000000014165AE28[(int)nTo].nFormat + 1;
    if (nFrom == nTo || nFrom == 0 || nTo == 0)
        return true;
    if (g_000000014165B130[nFromInfo].nRowDwords != 1 && g_000000014165B130[nFromInfo].nRowDwords != g_000000014165B130[nToInfo].nRowDwords)
        return false;
    if (!IsColour(g_000000014165B130[nFromInfo].n0C) || !IsColour(g_000000014165B130[nToInfo].n0C))
        return false;
    if (nFrom == 13 || nTo == 13)
        return false;
    return g_000000014165B130[nFromInfo].n0C <= g_000000014165B130[nToInfo].n0C;
}

// 0x00000001407E6420
bool sub_00000001407E6420()
{
    for (int i = 0; i < 26; ++i)
    {
        for (int j = 0; j < 26; ++j)
        {
            bool& b = g_0000000141DE7280[(int)(i * 26 + j)];
            b = false;
            if (CanCopy(i, j))
                b = true;
        }
    }
    return true;
}
