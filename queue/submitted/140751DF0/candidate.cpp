#include <cstring>

extern char g_0000000141E0A8B0[];           // 0x0000000141E0A8B0

int sub_0000000140B3B3D0(void* pDest, char* pSource, unsigned long long nMax);   // 0x0000000140B3B3D0
unsigned long long sub_0000000140B3B480(char* pString);   // 0x0000000140B3B480
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
bool sub_0000000140B4BEE0(const char* szPath);   // 0x0000000140B4BEE0
bool sub_0000000140B4D3A0(const char* path);   // 0x0000000140B4D3A0

// Copies as much of a text as fits.
inline unsigned long long CopyText(char* szTo, unsigned long long nSize, const char* szFrom, unsigned long long nLength)
{
    if (nSize > 0)
    {
        --nSize;
        const unsigned long long nCopy = nLength < nSize ? nLength : nSize;
        memcpy(szTo, szFrom, nCopy);
        szTo[nCopy] = '\0';
    }
    return nLength;
}
inline unsigned long long CopyText(char* szTo, unsigned long long nSize, const char* szFrom)
{
    return CopyText(szTo, nSize, szFrom, strlen(szFrom));
}
inline unsigned long long LengthUpTo(const char* sz, const char* pEnd)
{
    const char* p = sz;
    while (p < pEnd && *p)
        ++p;
    return p - sz;
}
inline char NextChar(const char** pp) { return *(*pp)++; }
inline char* FileName(char* sz)
{
    const char* pName = sz;
    const char* p = sz;
    while (int ch = NextChar(&p))
    {
        if (ch == '/' || ch == '\\')
            pName = p;
    }
    return const_cast<char*>(pName);
}
inline void CutFileName(char* szPath)
{
    char* const pName = FileName(szPath);
    if (pName == szPath)
    {
        *pName = '\0';
        return;
    }
    char* const pRoot = szPath + sub_0000000140B3B480(szPath);
    if (pName < pRoot)
    {
        *pRoot = '\0';
        return;
    }
    *pName = '\0';
}
inline const char* FindLastSlash(const char* sz)
{
    const char* pLast = nullptr;
    for (; *sz; ++sz)
    {
        if (*sz == '/' || *sz == '\\')
            pLast = sz;
    }
    return pLast;
}
struct Path_140751DF0
{
    char sz[780];                           // 0x000
};
inline void GetFolder(Path_140751DF0* pTo, const Path_140751DF0* pFrom)
{
    const char* const pSlash = FindLastSlash(pFrom->sz);
    if (pSlash)
        CopyText(pTo->sz, sizeof(pTo->sz), pFrom->sz, LengthUpTo(pFrom->sz, pSlash));
    else
        pTo->sz[0] = '\0';
}

// Finds the folder that holds the build's information file: the working folder, or one of the folders above the
// program's; the folder above the program's own when none has it.
// 0x0000000140751DF0
void sub_0000000140751DF0(char* szFolder, unsigned long long nSize)
{
    Path_140751DF0 tProgram;
    // 0x140B3B3D0 does not read its first argument; the image leaves szFolder in its register.
    sub_0000000140B3B3D0(szFolder, tProgram.sz, sizeof(tProgram.sz));
    CutFileName(tProgram.sz);
    Path_140751DF0 tFile;
    sub_0000000140B4CA00(tFile.sz, sizeof(tFile.sz), g_0000000141E0A8B0, ".build.info");
    if (sub_0000000140B4BEE0(tFile.sz))
    {
        CopyText(szFolder, nSize, g_0000000141E0A8B0);
        return;
    }
    Path_140751DF0 tAbove;
    GetFolder(&tAbove, &tProgram);
    Path_140751DF0 tSearch;
    CopyText(tSearch.sz, sizeof(tSearch.sz), tAbove.sz);
    while (sub_0000000140B4D3A0(tSearch.sz))
    {
        sub_0000000140B4CA00(tFile.sz, sizeof(tFile.sz), tSearch.sz, ".build.info");
        if (sub_0000000140B4BEE0(tFile.sz))
        {
            CopyText(szFolder, nSize, tSearch.sz);
            return;
        }
        sub_0000000140B4CA00(tSearch.sz, sizeof(tSearch.sz), tSearch.sz, "../");
    }
    CopyText(szFolder, nSize, tAbove.sz);
}
