int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
extern void* g_00000001419F0968;   // 0x00000001419F0968

__forceinline const char* Localize_140203F90(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

inline const char* D2LANG_GetStringFromTblIndex(unsigned short wKey)
{
    return (const char*)sub_00000001404C3B50(wKey, g_00000001419F0968);
}

// SKILLDESC_AppendScaledRange (Iblis-Codex): appends a line with a range to a description. Both ends are 8.8 fixed point,
// printed whole or with their fractions scaled by nMultiplier/256, between two optional strings (0x1506 is none).
// 0x0000000140203D30
void sub_0000000140203D30(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nMinValue, int nMaxValue, int nMultiplier)
{
    char szNumber[32];
    const int nMin = nMinValue / 256;
    const int nMinFraction = nMinValue % 256 * nMultiplier / 256;
    const int nMax = nMaxValue / 256;
    const int nMaxFraction = nMaxValue % 256 * nMultiplier / 256;
    if (!nMin && !nMax && !nMinFraction && !nMaxFraction)
        return;
    if (nMinFraction || nMaxFraction)
        sub_0000000140212F60(szNumber, "%d.%d-%d.%d", nMin, nMinFraction, nMax, nMaxFraction);
    else
        sub_0000000140212F60(szNumber, "%d-%d", nMin, nMax);
    if (wPrefix != 0x1506)
        sub_0000000140BC5F20(szOut, 0x800, D2LANG_GetStringFromTblIndex(wPrefix));
    sub_0000000140BC5F20(szOut, 0x800, szNumber);
    if (wSuffix != 0x1506)
        sub_0000000140BC5F20(szOut, 0x800, D2LANG_GetStringFromTblIndex(wSuffix));
    sub_0000000140BC5F20(szOut, 0x800, Localize_140203F90(StringView_1401EB9D0("newline", 7)));
}
