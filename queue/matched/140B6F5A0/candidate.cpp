#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int dwFlags, const char* lpSource, int cbSource, wchar_t* lpDest, int cchDest);
extern "C" __declspec(dllimport) int __stdcall CopyFileW(const wchar_t* lpExistingFileName, const wchar_t* lpNewFileName, int bFailIfExists);
char* sub_00000001414E10A4(const char* pString, int nCharacter);   // 0x00000001414E10A4

struct Report_140B6F5A0
{
    char unk000[0x410];                     // 0x000
    char szFolder[0x400];                   // 0x410
    int nFiles;                             // 0x810
    char aszFiles[16][0x400];               // 0x814
};

// Copies a string into a buffer, cutting it to fit. Returns the source's length.
__forceinline size_t StringCopy(char* pDest, const char* pSource, size_t nSize)
{
    char* d = pDest;
    const char* s = pSource;
    size_t n = nSize;
    if (n != 0)
    {
        while (--n != 0)
        {
            if ((*d++ = *s++) == 0)
                break;
        }
    }
    if (n == 0)
    {
        if (nSize != 0)
            *d = 0;
        while (*s++)
            ;
    }
    return s - pSource - 1;
}

__forceinline const char* GetFileName(const char* pPath)
{
    const char* pLast = nullptr;
    const char* p = sub_00000001414E10A4(pPath, '/');
    if (p)
        pLast = p;
    p = sub_00000001414E10A4(pPath, '\\');
    if (p && p > pLast)
        pLast = p;
    p = sub_00000001414E10A4(pPath, ':');
    if (p && p > pLast)
        pLast = p;
    return pLast ? pLast + 1 : pPath;
}

// Adds a file to the report, copying it into the report's folder first when asked.
// 0x0000000140B6F5A0
bool sub_0000000140B6F5A0_AddFile(Report_140B6F5A0* pReport, const char* pPath, bool bCopy)
{
    if (pReport->nFiles >= 16)
        return false;
    char szTarget[0x400];
    if (bCopy)
    {
        if (!pReport->szFolder[0])
            return false;
        size_t nLength = StringCopy(szTarget, pReport->szFolder, sizeof(szTarget));
        if (nLength >= sizeof(szTarget) - 1)
            return false;
        char* pEnd = szTarget + nLength;
        *pEnd++ = '/';
        size_t nLeft = szTarget + sizeof(szTarget) - pEnd;
        if (StringCopy(pEnd, GetFileName(pPath), nLeft) >= nLeft)
            return false;
        wchar_t wszSource[260];
        wchar_t wszTarget[260];
        if (MultiByteToWideChar(65001, 0, pPath, -1, wszSource, 260) && MultiByteToWideChar(65001, 0, szTarget, -1, wszTarget, 260))
            CopyFileW(wszSource, wszTarget, 1);
        pPath = szTarget;
    }
    else if (strlen(pPath) >= sizeof(szTarget))
        return false;
    StringCopy(pReport->aszFiles[pReport->nFiles], pPath, 0x400);
    ++pReport->nFiles;
    return true;
}
