#include <string.h>

unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// iblis: differs the function returns the full length and takes a 64-bit size

#define IsSlash(c) ((c) == '/' || (c) == '\\')

// Appends szSource to the string in szDest, a buffer of nSize bytes, always terminating it.
static __forceinline unsigned long long Append(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    unsigned long long n = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = n < nRoom - 1 ? n : nRoom - 1;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
    return n + nDestLength;
}
static __forceinline void CopyN(char* d, unsigned long long nSize, const char* q, unsigned long long n)
{
    unsigned long long nCopy = n < nSize - 1 ? n : nSize - 1;
    memcpy(d, q, nCopy);
    d[nCopy] = 0;
}
static __forceinline int Count(const char* p)
{
    int n = 0;
    for (; *p; ++p)
        if (IsSlash(*p))
            ++n;
    return n;
}
// Writes the path from the directory of szBase to szTarget: one "../" for each directory left, then the rest.
// 0x0000000140BC6FB0
unsigned long long sub_0000000140BC6FB0(char* szDest, unsigned long long nUnused, const char* szBase, const char* szTarget)
{
    unsigned long long nSize = 0x30C;
    const char* p = szBase;
    const char* pLastSlash = szBase;
    for (; *p; ++p)
        if (IsSlash(*p))
            pLastSlash = p;
    while (*szBase)
    {
        char c = *szTarget;
        if (!c || szBase == pLastSlash || memcmp(szBase, &c, 1) != 0)
            break;
        ++szBase;
        ++szTarget;
    }
    if (IsSlash(*szBase))
        ++szBase;
    if (IsSlash(*szTarget))
        ++szTarget;
    int nUp = 0;
    const char* p2 = szBase;
    while (char c = *p2)
    {
        if (IsSlash(c))
            ++nUp;
        ++p2;
    }
    *szDest = 0;
    for (int i = 0; i < nUp; ++i)
        Append(szDest, 0x30C, "../");
    return sub_0000000140BC5F20(szDest, 0x30C, szTarget);
}
