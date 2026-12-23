// Appends one stat line to a description: an optional prefix string with a colon (0x1506 is none), the signed value,
// a percent sign when asked, the suffix string and a newline. A zero value adds nothing.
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

__forceinline const char* Localize_14020DAB0(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

__forceinline void Append_14020DAB0(char* szOut, const char* pText)
{
    sub_0000000140BC5F20(szOut, 0x800, pText);
}

// 0x000000014020DAB0
void sub_000000014020DAB0(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nValue, int nUnused, bool bPercent)
{
    if (!nValue)
        return;
    char szNumber[32];
    sub_0000000140212F60(szNumber, nValue < 0 ? "%d" : "+%d", nValue);
    if (wPrefix != 0x1506)
    {
        Append_14020DAB0(szOut, (const char*)sub_00000001404C3B50(wPrefix, g_00000001419F0968));
        Append_14020DAB0(szOut, Localize_14020DAB0(StringView_1401EB9D0("colon", 5)));
        Append_14020DAB0(szOut, Localize_14020DAB0(StringView_1401EB9D0("space", 5)));
    }
    Append_14020DAB0(szOut, szNumber);
    if (bPercent)
        Append_14020DAB0(szOut, Localize_14020DAB0(StringView_1401EB9D0("percent", 7)));
    Append_14020DAB0(szOut, Localize_14020DAB0(StringView_1401EB9D0("space", 5)));
    Append_14020DAB0(szOut, (const char*)sub_00000001404C3B50(wSuffix, g_00000001419F0968));
    Append_14020DAB0(szOut, Localize_14020DAB0(StringView_1401EB9D0("newline", 7)));
}
