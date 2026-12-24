#include <wchar.h>
extern "C" __declspec(dllimport) unsigned int __stdcall GetModuleFileNameW(void* hModule, wchar_t* lpFilename, unsigned int nSize);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) unsigned int __stdcall GetProcessId(void* hProcess);
wchar_t* sub_00000001414E2B18(const wchar_t* pString, wchar_t nCharacter);   // 0x00000001414E2B18
extern bool g_0000000141E3F694;   // 0x0000000141E3F694
struct HINSTANCE__;
extern HINSTANCE__* ghDbgHelp;   // 0x0000000141E3F698
typedef unsigned int (__stdcall* FARPROC)();
extern FARPROC gpfnSymGetOptions;   // 0x0000000141E3F6A8
// iblis: differs called here with dbghelp's real signature
typedef unsigned int (__stdcall* PFN_SymSetOptions)(unsigned int dwOptions);
extern PFN_SymSetOptions gpfnSymSetOptions;   // 0x0000000141E3F6E8
// iblis: differs called here with dbghelp's real signature
typedef int (__stdcall* PFN_SymInitializeW)(void* hProcess, const wchar_t* szSearchPath, int bInvadeProcess);
extern PFN_SymInitializeW gpfnSymInitializeW;   // 0x0000000141E4F740
// iblis: differs called here with dbghelp's real signature
extern wchar_t g_0000000141E3F740[0x8000];   // 0x0000000141E3F740
extern void* g_0000000141C2D8E8;   // 0x0000000141C2D8E8

inline void* GetProcess()
{
    if (g_0000000141C2D8E8 == (void*)-1)
        g_0000000141C2D8E8 = GetCurrentProcess();
    return g_0000000141C2D8E8;
}

// Starts dbghelp's symbol handler once, searching the configured path or the executable's own folder.
// 0x0000000140B6ECD0
bool sub_0000000140B6ECD0_InitializeSymbols()
{
    if (g_0000000141E3F694)
        return true;
    if (!ghDbgHelp || !gpfnSymSetOptions || !gpfnSymInitializeW)
        return false;
    gpfnSymSetOptions(gpfnSymGetOptions() | 0x214);
    wchar_t szPath[0x8000];
    if (!g_0000000141E3F740[0])
    {
        GetModuleFileNameW(nullptr, szPath, 0x8000);
        wchar_t* pSlash = sub_00000001414E2B18(szPath, L'\\');
        if (pSlash)
            *pSlash = 0;
    }
    else
        wcsncpy_s(szPath, 0x8000, g_0000000141E3F740, (size_t)-1);
    int bInvade = GetProcessId(GetProcess()) != 0;
    if (!gpfnSymInitializeW(g_0000000141C2D8E8, szPath, bInvade) && (!bInvade || !gpfnSymInitializeW(g_0000000141C2D8E8, szPath, 0)))
        return false;
    g_0000000141E3F694 = true;
    return true;
}
