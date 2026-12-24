extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(memcpy)
#pragma intrinsic(strlen)

struct StringView_1401A9400{const char* data;unsigned long long size;};
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
void sub_000000014060D540(char* szOut, void* pUnused, const char* szFormat, const char* t0, int t1, int t2);   // 0x000000014060D540
const char* sub_0000000140B4BAA0(const char* szText, const char* szPattern);   // 0x0000000140B4BAA0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

inline void CopySized(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSource = strlen(szSource);
    if (nSize)
    {
        const unsigned long long nLength = nSource < nSize - 1 ? nSource : nSize - 1;
        memcpy(szDest, szSource, nLength);
        szDest[nLength] = 0;
    }
}
inline void INV_CopyText(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSource = strlen(szSource);
    const unsigned long long nLength = nSource < nSize - 1 ? nSource : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

inline const char* STR(unsigned short wKey)
{
    return (const char*)sub_0000000140477C70(wKey, g_00000001419018F8);
}

// Appends a stat line with a value shown to one decimal: the format's "%d" gets ".%d" after it for the tenths.
// 0x00000001401CACE0
void sub_00000001401CACE0(char* szText, unsigned short wFormat, unsigned short wLabel, int nValue, int nDivisor)
{
    if (wFormat == 0x1506 || wLabel == 0x1506)
        return;

    const int nDiv = nDivisor ? nDivisor : 1;
    const int nWhole = nValue / nDiv;
    int nTenths = nValue % nDiv * 10 / nDiv;
    if (nTenths < 0)
        nTenths = -nTenths;

    char szFormat[0x100];
    INV_CopyText(szFormat, STR(wFormat), sizeof(szFormat));
    if (nTenths)
    {
        char szDecimal[0x100] = ".%d";
        char* pFound = (char*)sub_0000000140B4BAA0(szFormat, "%d");
        if (pFound)
        {
            sub_0000000140B4BB80(szDecimal, sizeof(szDecimal), pFound + 2);
            CopySized(pFound + 2, szDecimal, sizeof(szDecimal) - strlen(pFound + 2));
        }
    }

    char szLine[200];
    sub_000000014060D540(szLine, nullptr, szFormat, STR(wLabel), nWhole, nTenths);
    sub_0000000140B4BB80(szText, 0x800, szLine);
    StringView_1401A9400 view = { "newline", 7 };
    sub_0000000140B4BB80(szText, 0x800, (const char*)sub_0000000140477D70(&view));
}
