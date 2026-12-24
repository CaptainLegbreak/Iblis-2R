int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
extern void* g_00000001419018F8;   // 0x00000001419018F8

__forceinline const char* Localize_1401C11B0(const StringView_1401A9400& tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

inline const char* D2LANG_GetStringFromTblIndex(unsigned short wKey)
{
    return (const char*)sub_0000000140477C70(wKey, g_00000001419018F8);
}

// SKILLDESC_AppendScaledRange (Iblis-Codex): appends a line with a range to a description. Both ends are 8.8 fixed point,
// printed whole or with their fractions scaled by nMultiplier/256, between two optional strings (0x1506 is none).
// 0x00000001401C0F50
void sub_00000001401C0F50(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nMinValue, int nMaxValue, int nMultiplier)
{
    char szNumber[32];
    const int nMin = nMinValue / 256;
    const int nMinFraction = nMinValue % 256 * nMultiplier / 256;
    const int nMax = nMaxValue / 256;
    const int nMaxFraction = nMaxValue % 256 * nMultiplier / 256;
    if (!nMin && !nMax && !nMinFraction && !nMaxFraction)
        return;
    if (nMinFraction || nMaxFraction)
        sub_00000001401CFEF0(szNumber, "%d.%d-%d.%d", nMin, nMinFraction, nMax, nMaxFraction);
    else
        sub_00000001401CFEF0(szNumber, "%d-%d", nMin, nMax);
    if (wPrefix != 0x1506)
        sub_0000000140B4BB80(szOut, 0x800, D2LANG_GetStringFromTblIndex(wPrefix));
    sub_0000000140B4BB80(szOut, 0x800, szNumber);
    if (wSuffix != 0x1506)
        sub_0000000140B4BB80(szOut, 0x800, D2LANG_GetStringFromTblIndex(wSuffix));
    sub_0000000140B4BB80(szOut, 0x800, Localize_1401C11B0(StringView_1401A9400("newline", 7)));
}
