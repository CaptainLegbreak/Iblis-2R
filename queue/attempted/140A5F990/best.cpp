// pmAftermath::Initialize: loads the NVIDIA Aftermath library, resolves its entry points, optionally enables GPU
// crash dumps with the three callbacks, and keeps the app info; without an app name and dump folder it logs an error.
typedef struct HINSTANCE__* HMODULE;
typedef void* (__stdcall* FARPROC_140A5F990)();
extern "C" __declspec(dllimport) FARPROC_140A5F990 __stdcall GetProcAddress(HMODULE hModule, const char* lpProcName);
int sub_0000000140BCE8D0(HMODULE* phModule);   // 0x0000000140BCE8D0

struct sub_0000000140A5F3D0_Table;
void sub_0000000140A5F3D0(void* pItem, int nKey, sub_0000000140A5F3D0_Table* pTable);   // 0x0000000140A5F3D0
void sub_0000000140A5F430(void* pItem, int nKey, void* pUser);   // 0x0000000140A5F430
typedef void (*Emit_140A5F5C0)(int nColumn, const char* szText);
struct Entry_140A5F5C0;
void sub_0000000140A5F5C0(Emit_140A5F5C0 pfnEmit, Entry_140A5F5C0* pEntry);   // 0x0000000140A5F5C0

struct ErrorOptions_140A5EE70 {unsigned char kind,kindHi;unsigned short padding;unsigned code;};
struct sub_0000000140A15620Result {void* pValue;};
struct sub_0000000140A15620Strc {
 void* pUnk0;void* pTarget;
 sub_0000000140A15620Result sub_0000000140A15620(int,void*,ErrorOptions_140A5EE70,void*,...); // 0x0000000140A15620
 // iblis: differs full caller severity 2 occupies R8D, and the packed 8-byte options value is forwarded unchanged through the fifth ABI slot; the verified callee only consumes severity low byte and forwards this value.
};

typedef int (*EnableGpuCrashDumps_140A5F990)(int nVersion, int nWatchFlags, int nFeatureFlags,
    void (*pfnCrashDump)(void*, int, sub_0000000140A5F3D0_Table*), void (*pfnShaderDebugInfo)(void*, int, void*),
    void (*pfnDescription)(Emit_140A5F5C0, Entry_140A5F5C0*), void* pUserData);

struct AppInfo_140A5F990
{
    const char* szName;   // 0x00
    int nVersion;   // 0x08
};

struct Aftermath_140A5F990
{
    char unk000[0x30];
    FARPROC_140A5F990 pfnReleaseContextHandle;   // 0x30
    FARPROC_140A5F990 pfnSetEventMarker;   // 0x38
    FARPROC_140A5F990 pfnGetData;   // 0x40
    FARPROC_140A5F990 pfnGetDeviceStatus;   // 0x48
    FARPROC_140A5F990 pfnGetPageFaultInformation;   // 0x50
    EnableGpuCrashDumps_140A5F990 pfnEnableGpuCrashDumps;   // 0x58
    FARPROC_140A5F990 pfnCreateDecoder;   // 0x60
    FARPROC_140A5F990 pfnDestroyDecoder;   // 0x68
    FARPROC_140A5F990 pfnGetBaseInfo;   // 0x70
    FARPROC_140A5F990 pfnGetDescriptionSize;   // 0x78
    FARPROC_140A5F990 pfnGetDescription;   // 0x80
    FARPROC_140A5F990 pfnGenerateJSON;   // 0x88
    FARPROC_140A5F990 pfnGetJSON;   // 0x90
    FARPROC_140A5F990 pfnGetShaderDebugInfoIdentifier;   // 0x98
    FARPROC_140A5F990 pfnGetShaderHash;   // 0xA0
    FARPROC_140A5F990 pfnGetShaderDebugName;   // 0xA8
    const char* szAppName;   // 0xB0
    int nAppVersion;   // 0xB8
    void* pDumpFolder;   // 0xC0
    char unk0C8[0x160 - 0xC8];
    char aDumpState[0x1D8 - 0x160];   // 0x160
    HMODULE hLibrary;   // 0x1D8

    void sub_0000000140A5F990(const AppInfo_140A5F990* pApp, bool bCrashDumps, void* pDumpFolder, int nFeatureFlags);
};

// 0x0000000140A5F990
void Aftermath_140A5F990::sub_0000000140A5F990(const AppInfo_140A5F990* pApp, bool bCrashDumps, void* pDumpFolder, int nFeatureFlags)
{
    if (!pApp->szName || !pDumpFolder)
    {
        ErrorOptions_140A5EE70 options;
        options.kind = 1;
        options.kindHi = 0;
        options.code = 0;
        ((sub_0000000140A15620Strc*)this)->sub_0000000140A15620(2, (void*)"pmAftermath::Initialize", options,
            (void*)"Aftermath Initialization Error: You must specify an app name and directory to write crash dumps.");
        return;
    }
    if (!sub_0000000140BCE8D0(&hLibrary))
    {
        pfnReleaseContextHandle = GetProcAddress(hLibrary, "GFSDK_Aftermath_ReleaseContextHandle");
        pfnSetEventMarker = GetProcAddress(hLibrary, "GFSDK_Aftermath_SetEventMarker");
        pfnGetData = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetData");
        pfnGetDeviceStatus = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetDeviceStatus");
        pfnGetPageFaultInformation = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetPageFaultInformation");
        pfnEnableGpuCrashDumps = (EnableGpuCrashDumps_140A5F990)GetProcAddress(hLibrary, "GFSDK_Aftermath_EnableGpuCrashDumps");
        pfnCreateDecoder = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_CreateDecoder");
        pfnDestroyDecoder = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_DestroyDecoder");
        pfnGetBaseInfo = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_GetBaseInfo");
        pfnGetDescriptionSize = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_GetDescriptionSize");
        pfnGetDescription = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_GetDescription");
        pfnGenerateJSON = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_GenerateJSON");
        pfnGetJSON = GetProcAddress(hLibrary, "GFSDK_Aftermath_GpuCrashDump_GetJSON");
        pfnGetShaderDebugInfoIdentifier = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetShaderDebugInfoIdentifier");
        pfnGetShaderHash = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetShaderHash");
        pfnGetShaderDebugName = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetShaderDebugName");
    }
    if (bCrashDumps && hLibrary)
        pfnEnableGpuCrashDumps(0x209, 1, nFeatureFlags, sub_0000000140A5F3D0, sub_0000000140A5F430, sub_0000000140A5F5C0, aDumpState);
    szAppName = pApp->szName;
    nAppVersion = pApp->nVersion;
    this->pDumpFolder = pDumpFolder;
}
