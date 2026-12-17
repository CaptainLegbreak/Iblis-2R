extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileW(const wchar_t* lpFileName, void* lpFindFileData);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int __cdecl wcscat_s(wchar_t* pszDest, unsigned long long nSize, const wchar_t* pszSrc);
extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

extern const int g_000000014165C98C;   // 0x000000014165C98C

struct FileFinder_140BC7AF0
{
    char tFindData[0x250];                  // 0x000 WIN32_FIND_DATAW
    void* hFind;                            // 0x250
    bool bDone;                             // 0x258
};

// Starts listing the folder pszFolder (UTF-8): finds its first entry into the finder; returns the Windows error
// when the folder cannot be listed.
// 0x0000000140BC7AF0
int sub_0000000140BC7AF0(FileFinder_140BC7AF0* pFinder, const char* pszFolder)
{
    wchar_t szPattern[260];
    pFinder->hFind = (void*)-1;
    MultiByteToWideChar(65001, 0, pszFolder, (int)strlen(pszFolder) + 1, szPattern, 260);
    wcscat_s(szPattern, 260, L"/*.*");
    void* hFind = FindFirstFileW(szPattern, pFinder->tFindData);
    pFinder->hFind = hFind;
    pFinder->bDone = false;
    if (hFind == (void*)-1)
        return GetLastError();
    return g_000000014165C98C;
}
