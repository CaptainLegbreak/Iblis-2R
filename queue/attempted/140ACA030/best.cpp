// iblis: std:c++17
#include <string.h>
#include <initializer_list>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
unsigned long long sub_0000000140AC9A80(char* pDest, unsigned long long nSize, const char* pSource);   // 0x0000000140AC9A80
unsigned char sub_0000000140ADE740(char* szOut);   // 0x0000000140ADE740
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00

// Copies a text to the place that is left, and moves that place on.
inline unsigned long long Put(char*& szOut, unsigned long long& nRoom, const char* szText)
{
    const unsigned long long nLength = sub_0000000140AC9A80(szOut, nRoom, szText);
    if (nLength < nRoom)
    {
        szOut += nLength;
        nRoom -= nLength;
    }
    else
        nRoom = 0;
    return nLength;
}

inline unsigned long long PutLast(char* szOut, unsigned long long nRoom, const char* szText)
{
    const unsigned long long nLength = sub_0000000140AC9A80(szOut, nRoom, szText);
    if (nLength < nRoom)
        szOut[nLength] = 0;
    return nLength;
}

template <class T> inline unsigned long long Rest(char* szOut, unsigned long long nRoom, const T& szText) { return PutLast(szOut, nRoom, szText); }
template <class T, class... R> inline unsigned long long Rest(char* szOut, unsigned long long nRoom, const T& szText, const R&... tRest)
{
    const unsigned long long nLength = Put(szOut, nRoom, szText);
    return Rest(szOut, nRoom, tRest...) + nLength;
}
template <class... T> inline unsigned long long Concat(char* szOut, unsigned long long nRoom, const T&... szText) { return Rest(szOut, nRoom, szText...); }

inline unsigned long long FolderSize(const char* sz, unsigned long long n) { unsigned long long nTotal = strlen(sz); nTotal += n; return nTotal + 1; }
// Joins the folder of the armadillo keys, a key's name and the ending of its file.
// 0x0000000140ACA030
unsigned char sub_0000000140ACA030(char* szOut, const char* szKey)
{
    if (!szKey || !*szKey)
        return 3;
    char szFolder[0x30C];
    char szName[0x30C];
    sub_0000000140ADE740(szFolder);
    const unsigned long long nLength = Concat(szName, sizeof(szName), szKey, ".ak");
    if (strlen(szFolder) + nLength + 1 > sizeof(szName))
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Path to armadillo key '%s' is too long. It exceeds %d characters.", szKey, 0x30C);
        return 1;
    }
    sub_0000000140B4CA00(szOut, 0x30C, szFolder, szName);
    return 0;
}
