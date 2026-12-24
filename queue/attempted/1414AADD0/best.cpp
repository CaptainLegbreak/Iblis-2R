// Returns the path of a file in one of the user's shell folders, in memory from LocalAlloc; null when it can't be had.
#include <cstring>
#include <cwchar>
typedef struct HINSTANCE__* HMODULE;
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HMODULE hModule, const char* szName);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int nFlags, unsigned long long nSize);

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220
HMODULE sub_00000001414AC9A0_LoadSystemLibrary(const wchar_t* szFile, unsigned long nFlags);   // 0x00000001414AC9A0
long sub_00000001405E88E0(wchar_t* pszDest, unsigned long long cchDest, const wchar_t* pszSrc);   // 0x00000001405E88E0
long sub_00000001405E8950(wchar_t* pszDest, unsigned long long cchDest, const wchar_t* pszSrc);   // 0x00000001405E8950

typedef long (__stdcall* GetFolderPath_1414AADD0)(void* hWnd, int nFolder, void* hToken, unsigned long nFlags, wchar_t* szPath);
extern HMODULE g_0000000141C4BA98;   // 0x0000000141C4BA98
extern GetFolderPath_1414AADD0 g_0000000141C4BAA0;   // 0x0000000141C4BAA0

// 0x00000001414AADD0
wchar_t* sub_00000001414AADD0(int nFolder, const wchar_t* szFile)
{
    wchar_t* szResult = nullptr;
    if (szFile)
    {
        wchar_t szFolder[261] = { 0 };
        if (!g_0000000141C4BA98)
        {
            g_0000000141C4BA98 = sub_00000001414AC9A0_LoadSystemLibrary(L"shell32.dll", 0);
            if (g_0000000141C4BA98)
                g_0000000141C4BAA0 = (GetFolderPath_1414AADD0)GetProcAddress(g_0000000141C4BA98, "SHGetFolderPathW");
        }
        GetFolderPath_1414AADD0 pfnGetFolderPath = g_0000000141C4BAA0;
        if (!pfnGetFolderPath)
            return nullptr;
        g_000000014154F220((void*)pfnGetFolderPath);
        if (pfnGetFolderPath(nullptr, nFolder, nullptr, 0, szFolder) == 0)
        {
            unsigned long long nLength = wcslen(szFile) + wcslen(szFolder) + 2;
            szResult = (wchar_t*)LocalAlloc(0x40, nLength * sizeof(wchar_t));
            if (!szResult)
                return nullptr;
            sub_00000001405E88E0(szResult, nLength, szFolder);
            sub_00000001405E8950(szResult, nLength, L"\\");
            sub_00000001405E8950(szResult, nLength, szFile);
        }
    }
    return szResult;
}
