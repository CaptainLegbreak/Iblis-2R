#include <string.h>
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) long __stdcall SHGetFolderPathW(void* hWindow, int nFolder, void* hToken, unsigned long nFlags, wchar_t* szPath);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long nFlags, const wchar_t* szFrom, int nFrom, char* szTo, int nTo, const char* szDefault, int* pUsedDefault);
unsigned long sub_0000000140B4D460(const char* szPath, bool bCreateParents);   // 0x0000000140B4D460

unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
void sub_0000000140B4C850(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140B4C850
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
// 0x0000000140B4CA00
inline void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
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
        sub_0000000140B4BB80(szOut, nSize, szPath);
    }
    sub_0000000140B4C850(szOut, nSize, szOut);
}

// The user's documents folder, in UTF-8.
// 0x0000000140B3B560
inline bool sub_0000000140B3B560(char* szOut, int nSize)
{
    wchar_t szWide[260];
    if (!nSize)
        return false;
    *szOut = 0;
    if (SHGetFolderPathW(nullptr, 5, nullptr, 0, szWide) < 0)
        return false;
    return WideCharToMultiByte(65001, 0, szWide, -1, szOut, nSize, nullptr, nullptr) != 0;
}

// The folder of the game's logs, in the user's documents; it is made when it isn't there.
// 0x000000014075F260
void sub_000000014075F260(char* szPath)
{
    *szPath = 0;
    char szDocuments[260];
    if (sub_0000000140B3B560(szDocuments, sizeof(szDocuments)))
    {
        sub_0000000140B4CA00(szPath, 260, szDocuments, "Diablo II\\GameLogs");
        sub_0000000140B4D460(szPath, true);
    } 
}
