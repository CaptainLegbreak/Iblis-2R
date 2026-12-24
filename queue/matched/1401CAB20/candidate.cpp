// Appends one stat line to a description: an optional prefix string with a colon (0x1506 is none), the signed value,
// a percent sign when asked, the suffix string and a newline. A zero value adds nothing.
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

__forceinline const char* Localize_1401CAB20(const StringView_1401A9400& tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

__forceinline void Append_1401CAB20(char* szOut, const char* pText)
{
    sub_0000000140B4BB80(szOut, 0x800, pText);
}

// 0x00000001401CAB20
void sub_00000001401CAB20(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nValue, int nUnused, bool bPercent)
{
    if (!nValue)
        return;
    char szNumber[32];
    sub_00000001401CFEF0(szNumber, nValue < 0 ? "%d" : "+%d", nValue);
    if (wPrefix != 0x1506)
    {
        Append_1401CAB20(szOut, (const char*)sub_0000000140477C70(wPrefix, g_00000001419018F8));
        Append_1401CAB20(szOut, Localize_1401CAB20(StringView_1401A9400("colon", 5)));
        Append_1401CAB20(szOut, Localize_1401CAB20(StringView_1401A9400("space", 5)));
    }
    Append_1401CAB20(szOut, szNumber);
    if (bPercent)
        Append_1401CAB20(szOut, Localize_1401CAB20(StringView_1401A9400("percent", 7)));
    Append_1401CAB20(szOut, Localize_1401CAB20(StringView_1401A9400("space", 5)));
    Append_1401CAB20(szOut, (const char*)sub_0000000140477C70(wSuffix, g_00000001419018F8));
    Append_1401CAB20(szOut, Localize_1401CAB20(StringView_1401A9400("newline", 7)));
}
