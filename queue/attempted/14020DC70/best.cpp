extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(memcpy)
#pragma intrinsic(strlen)

struct StringView_1401EB9D0{const char* data;unsigned long long size;};
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
extern void* g_00000001419F0968;   // 0x00000001419F0968
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
void sub_000000014067CED0(char* szOut, void* pUnused, const char* szFormat, const char* t0, int t1, int t2);   // 0x000000014067CED0
const char* sub_0000000140BC5DE0(const char* szText, const char* szPattern);   // 0x0000000140BC5DE0
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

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
    return (const char*)sub_00000001404C3B50(wKey, g_00000001419F0968);
}

// Appends a stat line with a value shown to one decimal: the format's "%d" gets ".%d" after it for the tenths.
// 0x000000014020DC70
void sub_000000014020DC70(char* szText, unsigned short wFormat, unsigned short wLabel, int nValue, int nDivisor)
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
        char* pFound = (char*)sub_0000000140BC5DE0(szFormat, "%d");
        if (pFound)
        {
            sub_0000000140BC5F20(szDecimal, sizeof(szDecimal), pFound + 2);
            CopySized(pFound + 2, szDecimal, sizeof(szDecimal) - strlen(pFound + 2));
        }
    }

    char szLine[200];
    sub_000000014067CED0(szLine, nullptr, szFormat, STR(wLabel), nWhole, nTenths);
    sub_0000000140BC5F20(szText, 0x800, szLine);
    StringView_1401EB9D0 view = { "newline", 7 };
    sub_0000000140BC5F20(szText, 0x800, (const char*)sub_00000001404C3C50(&view));
}
