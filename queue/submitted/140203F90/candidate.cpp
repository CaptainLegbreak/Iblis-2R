// Appends one stat line to a description: the value is 8.8 fixed point, printed as a whole number or as whole.fraction
// (the fraction scaled by nScale/256), with a plus sign when asked and not negative, between an optional prefix and
// suffix string (0x1506 is none), then a newline. A zero value adds nothing.
int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
extern void* g_00000001419F0968;   // 0x00000001419F0968

__forceinline const char* Localize_140203F90(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

// 0x0000000140203F90
void sub_0000000140203F90(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nValue, int nScale, bool bPlus)
{
    if (!nValue)
        return;
    char szNumber[32];
    const int nWhole = nValue / 256;
    const int nFraction = nValue % 256 * nScale / 256;
    if (nWhole || nFraction)
    {
        if (nFraction)
            sub_0000000140212F60(szNumber, bPlus && nWhole >= 0 ? "+%d.%d" : "%d.%d", nWhole, nFraction);
        else
            sub_0000000140212F60(szNumber, bPlus && nWhole >= 0 ? "+%d" : "%d", nWhole);
    }
    if (wPrefix != 0x1506)
        sub_0000000140BC5F20(szOut, 0x800, (const char*)sub_00000001404C3B50(wPrefix, g_00000001419F0968));
    sub_0000000140BC5F20(szOut, 0x800, szNumber);
    if (wSuffix != 0x1506)
        sub_0000000140BC5F20(szOut, 0x800, (const char*)sub_00000001404C3B50(wSuffix, g_00000001419F0968));
    sub_0000000140BC5F20(szOut, 0x800, Localize_140203F90(StringView_1401EB9D0("newline", 7)));
}
