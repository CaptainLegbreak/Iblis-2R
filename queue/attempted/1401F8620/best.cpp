// Picks the folder prefix for a data file: "base/" for storage 1 and 2, "invalid/" for 0, and none
// for storage 3 or for the sound tables (sounds, soundenviron), which live outside base/.
#include "D2Assert.h"

typedef unsigned long long size_t;
extern "C" size_t strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void*, const void*, size_t);
#pragma intrinsic(memcpy)

struct StringView_1401F8620
{
    const char* pData;
    size_t nLength;
};

struct PathBuffer_1401F8620
{
    char szPath[260 * 3];
};

extern const StringView_1401F8620 g_0000000141639B50[2];   // 0x0000000141639B50
extern const char* const g_0000000141639BD0[4];            // 0x0000000141639BD0

static inline int ToLower_1401F8620(char c)
{
    return (unsigned char)(c - 'A') <= 'Z' - 'A' ? c + ('a' - 'A') : c;
}

static inline int CompareNoCase_1401F8620(StringView_1401F8620 a, StringView_1401F8620 b)
{
    const char* pA = a.pData;
    const char* pAEnd = a.pData + a.nLength;
    const char* pB = b.pData;
    const char* pBEnd = b.pData + b.nLength;
    for (; pA != pAEnd; ++pA, ++pB)
    {
        if (pB == pBEnd)
            break;
        int nA = ToLower_1401F8620(*pA);
        int nB = ToLower_1401F8620(*pB);
        if (nA != nB)
            return nA < nB ? -1 : 1;
    }
    if (a.nLength < b.nLength)
        return -1;
    if (a.nLength > b.nLength)
        return 1;
    return 0;
}

static inline PathBuffer_1401F8620 StripExtension_1401F8620(const char* szPath)
{
    PathBuffer_1401F8620 tResult;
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

static inline size_t Length_1401F8620(const char* sz)
{
    const char* p = sz;
    while (*p)
        ++p;
    return p - sz;
}

// 0x00000001401F8620
const char* sub_00000001401F8620(unsigned char nStorage, StringView_1401F8620 svPath)
{
    D2_ASSERT((unsigned char)(nStorage - 1) <= 2);

    if (nStorage < 3)
    {
        PathBuffer_1401F8620 tName = StripExtension_1401F8620(svPath.pData);
        StringView_1401F8620 svName = { tName.szPath, Length_1401F8620(tName.szPath) };
        for (const StringView_1401F8620& svSound : g_0000000141639B50)
        {
            if (CompareNoCase_1401F8620(svSound, svName) == 0)
            {
                nStorage = 3;
                break;
            }
        }
    }
    return g_0000000141639BD0[nStorage];
}
