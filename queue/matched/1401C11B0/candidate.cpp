// Appends one stat line to a description: the value is 8.8 fixed point, printed as a whole number or as whole.fraction
// (the fraction scaled by nScale/256), with a plus sign when asked and not negative, between an optional prefix and
// suffix string (0x1506 is none), then a newline. A zero value adds nothing.
int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
extern void* g_00000001419018F8;   // 0x00000001419018F8

__forceinline const char* Localize_1401C11B0(const StringView_1401A9400& tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

// 0x00000001401C11B0
void sub_00000001401C11B0(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nValue, int nScale, bool bPlus)
{
    if (!nValue)
        return;
    char szNumber[32];
    const int nWhole = nValue / 256;
    const int nFraction = nValue % 256 * nScale / 256;
    if (nWhole || nFraction)
    {
        if (nFraction)
            sub_00000001401CFEF0(szNumber, bPlus && nWhole >= 0 ? "+%d.%d" : "%d.%d", nWhole, nFraction);
        else
            sub_00000001401CFEF0(szNumber, bPlus && nWhole >= 0 ? "+%d" : "%d", nWhole);
    }
    if (wPrefix != 0x1506)
        sub_0000000140B4BB80(szOut, 0x800, (const char*)sub_0000000140477C70(wPrefix, g_00000001419018F8));
    sub_0000000140B4BB80(szOut, 0x800, szNumber);
    if (wSuffix != 0x1506)
        sub_0000000140B4BB80(szOut, 0x800, (const char*)sub_0000000140477C70(wSuffix, g_00000001419018F8));
    sub_0000000140B4BB80(szOut, 0x800, Localize_1401C11B0(StringView_1401A9400("newline", 7)));
}
