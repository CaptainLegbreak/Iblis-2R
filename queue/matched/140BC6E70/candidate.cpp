#include <string.h>
#pragma intrinsic(strlen)

unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// iblis: differs strlcat takes a size_t size and returns the wanted length
void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0
// iblis: differs the size is a size_t

__forceinline unsigned long long StrCopy(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize)
    {
        unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}

__forceinline unsigned long long StrCat(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    return nDestLength + StrCopy(szDest + nDestLength, nRoom, szSource);
}

inline bool IsSlash(char c) { return c == '/' || c == '\\'; }

// Joins a relative path to a base path in the caller's buffer (an absolute one replaces it) and normalizes the result.
// 0x0000000140BC6E70
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
{
    if (szBase && szBase != szOut)
        StrCopy(szOut, nSize, szBase);
    char* pEnd = szOut + strlen(szOut);
    if (pEnd > szOut)
    {
        if (pEnd[-1] == '\\')
            pEnd[-1] = '/';
        else if (pEnd[-1] != '/')
            StrCat(szOut, nSize, "/");
    }
    if (szPath && *szPath)
    {
        if (IsSlash(szPath[0]) || (szPath[1] == ':' && IsSlash(szPath[2])))
            *szOut = 0;
        sub_0000000140BC5F20(szOut, nSize, szPath);
    }
    sub_0000000140BC6CC0(szOut, nSize, szOut);
}
