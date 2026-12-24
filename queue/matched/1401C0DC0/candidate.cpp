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

// SKILLDESC_AppendFrameRange (Iblis-Codex): appends a line with a time range in seconds to a description, from a lowest
// and a highest number of frames (25 a second), with one decimal when either needs it. Nothing is added when both are zero.
// 0x00000001401C0DC0
void sub_00000001401C0DC0(char* szOut, unsigned short wKey, int nMinFrames, int nMaxFrames)
{
    char szNumber[32];
    const int nMin = nMinFrames / 25;
    const int nMinFraction = nMinFrames % 25 * 10 / 25;
    const int nMax = nMaxFrames / 25;
    const int nMaxFraction = nMaxFrames % 25 * 10 / 25;
    if (!nMin && !nMinFraction && !nMax && !nMaxFraction)
        return;
    if (nMinFraction || nMaxFraction)
        sub_00000001401CFEF0(szNumber, "%d.%d-%d.%d", nMin, nMinFraction, nMax, nMaxFraction);
    else
        sub_00000001401CFEF0(szNumber, "%d-%d", nMin, nMax);
    sub_0000000140B4BB80(szOut, 0x800, D2LANG_GetStringFromTblIndex(0x10B0));
    sub_0000000140B4BB80(szOut, 0x800, szNumber);
    sub_0000000140B4BB80(szOut, 0x800, D2LANG_GetStringFromTblIndex(0x10AC));
    sub_0000000140B4BB80(szOut, 0x800, Localize_1401C11B0(StringView_1401A9400("newline", 7)));
}
