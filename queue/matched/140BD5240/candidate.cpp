extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szFileName, unsigned long nSize);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
wchar_t* sub_0000000141571158(const wchar_t* pString, wchar_t nCharacter);   // 0x0000000141571158

typedef int (*SymInitializeFn_141E53978)(void* hProcess, const wchar_t* szSearchPath, int bInvadeProcess);
extern SymInitializeFn_141E53978 g_0000000141E53978;   // 0x0000000141E53978

// Starts the symbol handler for this process, searching the folder the executable is in.
// 0x0000000140BD5240
void sub_0000000140BD5240()
{
    wchar_t szPath[260];
    szPath[0] = 0;
    GetModuleFileNameW(nullptr, szPath, 260);
    wchar_t* pSlash = sub_0000000141571158(szPath, L'/');
    wchar_t* pBackslash = sub_0000000141571158(szPath, L'\\');
    if (!pSlash || (pBackslash && pSlash < pBackslash))
        pSlash = pBackslash;
    if (pSlash)
        *pSlash = 0;
    SymInitializeFn_141E53978 pfnInitialize = g_0000000141E53978;
    pfnInitialize(GetCurrentProcess(), szPath, 1);
}
