// Returns the path of a file in one of the user's shell folders, in memory from LocalAlloc; null when it can't be had.
#include <cstring>
#include <cwchar>
typedef struct HINSTANCE__* HMODULE;
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HMODULE hModule, const char* szName);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int nFlags, unsigned long long nSize);

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258
HMODULE sub_000000014153AFE0_LoadSystemLibrary(const wchar_t* szFile, unsigned long nFlags);   // 0x000000014153AFE0
long sub_0000000140658220(wchar_t* pszDest, unsigned long long cchDest, const wchar_t* pszSrc);   // 0x0000000140658220
long sub_0000000140658290(wchar_t* pszDest, unsigned long long cchDest, const wchar_t* pszSrc);   // 0x0000000140658290

typedef long (__stdcall* GetFolderPath_141539410)(void* hWnd, int nFolder, void* hToken, unsigned long nFlags, wchar_t* szPath);
extern HMODULE g_0000000141D3AC98;   // 0x0000000141D3AC98
extern GetFolderPath_141539410 g_0000000141D3ACA0;   // 0x0000000141D3ACA0

// 0x0000000141539410
wchar_t* sub_0000000141539410(int nFolder, const wchar_t* szFile)
{
    wchar_t* szResult = nullptr;
    if (szFile)
    {
        wchar_t szFolder[261] = { 0 };
        if (!g_0000000141D3AC98)
        {
            g_0000000141D3AC98 = sub_000000014153AFE0_LoadSystemLibrary(L"shell32.dll", 0);
            if (g_0000000141D3AC98)
                g_0000000141D3ACA0 = (GetFolderPath_141539410)GetProcAddress(g_0000000141D3AC98, "SHGetFolderPathW");
        }
        GetFolderPath_141539410 pfnGetFolderPath = g_0000000141D3ACA0;
        if (!pfnGetFolderPath)
            return nullptr;
        g_00000001415DD258((void*)pfnGetFolderPath);
        if (pfnGetFolderPath(nullptr, nFolder, nullptr, 0, szFolder) == 0)
        {
            unsigned long long nLength = wcslen(szFile) + wcslen(szFolder) + 2;
            szResult = (wchar_t*)LocalAlloc(0x40, nLength * sizeof(wchar_t));
            if (!szResult)
                return nullptr;
            sub_0000000140658220(szResult, nLength, szFolder);
            sub_0000000140658290(szResult, nLength, L"\\");
            sub_0000000140658290(szResult, nLength, szFile);
        }
    }
    return szResult;
}
