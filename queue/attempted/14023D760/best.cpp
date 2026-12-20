// Picks the folder prefix for a data file: "base/" for storage 1 and 2, "invalid/" for 0, and none
// for storage 3 or for the sound tables (sounds, soundenviron), which live outside base/.
#include "D2Assert.h"

typedef unsigned long long size_t;
extern "C" size_t strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void*, const void*, size_t);
#pragma intrinsic(memcpy)

struct StringView_14023D760
{
    const char* pData;
    size_t nLength;
};

struct PathBuffer_14023D760
{
    char szPath[260 * 3];
};

extern const StringView_14023D760 g_0000000141725E20[2];   // 0x0000000141725E20
extern const char* const g_0000000141725EA0[4];            // 0x0000000141725EA0

static inline int ToLower_14023D760(char c)
{
    return (unsigned char)(c - 'A') <= 'Z' - 'A' ? c + ('a' - 'A') : c;
}

static inline int CompareNoCase_14023D760(StringView_14023D760 a, StringView_14023D760 b)
{
    const char* pA = a.pData;
    const char* pAEnd = a.pData + a.nLength;
    const char* pB = b.pData;
    const char* pBEnd = b.pData + b.nLength;
    for (; pA != pAEnd; ++pA, ++pB)
    {
        if (pB == pBEnd)
            break;
        int nA = ToLower_14023D760(*pA);
        int nB = ToLower_14023D760(*pB);
        if (nA != nB)
            return nA < nB ? -1 : 1;
    }
    if (a.nLength < b.nLength)
        return -1;
    if (a.nLength > b.nLength)
        return 1;
    return 0;
}

static inline PathBuffer_14023D760 StripExtension_14023D760(const char* szPath)
{
    PathBuffer_14023D760 tResult;
    size_t nSource = strlen(szPath);
    size_t nLength = nSource < sizeof(tResult.szPath) - 1 ? nSource : sizeof(tResult.szPath) - 1;
    memcpy(tResult.szPath, szPath, nLength);
    tResult.szPath[nLength] = 0;

    char* pDot = nullptr;
    bool bComponentStart = true;
    char* p = tResult.szPath;
    for (; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
        {
            pDot = nullptr;
            bComponentStart = true;
        }
        else if (*p == '.' && !bComponentStart)
        {
            pDot = p;
        }
        else
        {
            bComponentStart = false;
        }
    }
    if (pDot)
        p = pDot;
    *p = 0;
    return tResult;
}

static inline size_t Length_14023D760(const char* sz)
{
    const char* p = sz;
    while (*p)
        ++p;
    return p - sz;
}

// 0x000000014023D760
const char* sub_000000014023D760(unsigned char nStorage, StringView_14023D760 svPath)
{
    D2_ASSERT((unsigned char)(nStorage - 1) <= 2);

    if (nStorage < 3)
    {
        PathBuffer_14023D760 tName = StripExtension_14023D760(svPath.pData);
        StringView_14023D760 svName = { tName.szPath, Length_14023D760(tName.szPath) };
        for (const StringView_14023D760& svSound : g_0000000141725E20)
        {
            if (CompareNoCase_14023D760(svSound, svName) == 0)
            {
                nStorage = 3;
                break;
            }
        }
    }
    return g_0000000141725EA0[nStorage];
}
