// D2R's Fog exception helper (Kernel|Callstack). Adapted from Iblis-Codex's EXCEPTIONS_LoadImageHlp (1.14d 0x0040D5B0):
// D2R resolves RtlCaptureContext and the 64-bit dbghelp entry points and preloads symbols on a thread.

typedef void* HMODULE;
typedef void* FARPROC;

extern "C" __declspec(dllimport) HMODULE __stdcall GetModuleHandleA(const char* szModuleName);
extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryA(const char* szLibFileName);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* szProcName);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* pThreadAttributes, unsigned long long nStackSize, unsigned long (*pfnStartAddress)(void*), void* pParameter, unsigned long nCreationFlags, unsigned long* pThreadId);

struct D2LogCategoryStrc
{
    int nId;
};

struct D2ExceptionConfigStrc
{
    char _unk0x00[0x78];
    unsigned char bPreloadSymbols;
};

void* sub_0000000140A3D8C0(void* pObject, const char* szName);   // 0x0000000140A3D8C0
// iblis: differs the call passes the category name in rdx (the verified body forwards it to 0x140A57D50)
void sub_0000000140A3D890(int bEnd, int nCategory, const char* szName);   // 0x0000000140A3D890
void sub_0000000140A3D710(int nLevel, int nCategory, const char* szMessage);   // 0x0000000140A3D710
unsigned long sub_0000000140A6BF10(void* pParameter);   // 0x0000000140A6BF10

extern int gnCallstackLogCategory;   // 0x00000001427DA180
extern bool gbImageHlpLoaded;   // 0x00000001434CD8E0
extern HMODULE ghImageHlp;   // 0x00000001434CD8E8
extern FARPROC gpfnRtlCaptureContext;   // 0x00000001434CD8F0
extern FARPROC gpfnSymInitialize;   // 0x00000001434CD8F8
extern FARPROC gpfnSymCleanup;   // 0x00000001434CD900
extern FARPROC gpfnSymFromAddr;   // 0x00000001434CD908
extern FARPROC gpfnUnDecorateSymbolName;   // 0x00000001434CD910
extern FARPROC gpfnSymFunctionTableAccess64;   // 0x00000001434CD918
extern FARPROC gpfnSymGetModuleBase64;   // 0x00000001434CD920
extern FARPROC gpfnSymGetLineFromAddr64;   // 0x00000001434CD928

// 0x0000000140A6BBE0
bool EXCEPTIONS_LoadImageHlp(void* pUnused, D2ExceptionConfigStrc* pConfig)
{
    D2LogCategoryStrc tCategory;
    gnCallstackLogCategory = static_cast<D2LogCategoryStrc*>(sub_0000000140A3D8C0(&tCategory, "Kernel|Callstack"))->nId;
    sub_0000000140A3D890(0, gnCallstackLogCategory, "Kernel|Callstack");

    HMODULE hKernel = GetModuleHandleA("kernel32.dll");
    if (!hKernel)
    {
        sub_0000000140A3D710(3, gnCallstackLogCategory, "Cannot load 'kernel32.dll' module");
        return false;
    }

    gpfnRtlCaptureContext = GetProcAddress(hKernel, "RtlCaptureContext");
    if (!gpfnRtlCaptureContext)
    {
        sub_0000000140A3D710(3, gnCallstackLogCategory, "'RtlCaptureContext' not found in kernel32.dll");
    }

    ghImageHlp = LoadLibraryA("dbghelp.dll");
    if (ghImageHlp)
    {
        gpfnSymInitialize = GetProcAddress(ghImageHlp, "SymInitialize");
        gpfnSymCleanup = GetProcAddress(ghImageHlp, "SymCleanup");
        gpfnSymFromAddr = GetProcAddress(ghImageHlp, "SymFromAddr");
        gpfnUnDecorateSymbolName = GetProcAddress(ghImageHlp, "UnDecorateSymbolName");
        gpfnSymFunctionTableAccess64 = GetProcAddress(ghImageHlp, "SymFunctionTableAccess64");
        gpfnSymGetModuleBase64 = GetProcAddress(ghImageHlp, "SymGetModuleBase64");
        gpfnSymGetLineFromAddr64 = GetProcAddress(ghImageHlp, "SymGetLineFromAddr64");
        gbImageHlpLoaded = gpfnSymInitialize && gpfnSymCleanup && gpfnSymFromAddr && gpfnUnDecorateSymbolName
            && gpfnSymFunctionTableAccess64 && gpfnSymGetModuleBase64 && gpfnSymGetLineFromAddr64;
    }
    else
    {
        sub_0000000140A3D710(2, gnCallstackLogCategory, "'dbghelp.dll' not found, stacktrace resolution will not be available.");
    }

    if (pConfig->bPreloadSymbols == 1)
    {
        if (!CreateThread(nullptr, 0, sub_0000000140A6BF10, nullptr, 0, nullptr))
        {
            sub_0000000140A3D710(2, gnCallstackLogCategory, "Failed creating dbghelp symboals preloader thread.");
        }
    }

    sub_0000000140A3D890(1, gnCallstackLogCategory, "Kernel|Callstack");
    return true;
}
