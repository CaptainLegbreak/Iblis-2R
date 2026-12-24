extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szFileName, unsigned long nSize);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
wchar_t* sub_00000001414E2B18(const wchar_t* pString, wchar_t nCharacter);   // 0x00000001414E2B18

typedef int (*SymInitializeFn_141D645A8)(void* hProcess, const wchar_t* szSearchPath, int bInvadeProcess);
extern SymInitializeFn_141D645A8 g_0000000141D645A8;   // 0x0000000141D645A8

// Starts the symbol handler for this process, searching the folder the executable is in.
// 0x0000000140B5A650
void sub_0000000140B5A650()
{
    wchar_t szPath[260];
    szPath[0] = 0;
    GetModuleFileNameW(nullptr, szPath, 260);
    wchar_t* pSlash = sub_00000001414E2B18(szPath, L'/');
    wchar_t* pBackslash = sub_00000001414E2B18(szPath, L'\\');
    if (!pSlash || (pBackslash && pSlash < pBackslash))
        pSlash = pBackslash;
    if (pSlash)
        *pSlash = 0;
    SymInitializeFn_141D645A8 pfnInitialize = g_0000000141D645A8;
    pfnInitialize(GetCurrentProcess(), szPath, 1);
}
