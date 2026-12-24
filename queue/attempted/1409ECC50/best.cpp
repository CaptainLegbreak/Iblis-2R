// pmAftermath::Initialize: loads the NVIDIA Aftermath library, resolves its entry points, optionally enables GPU
// crash dumps with the three callbacks, and keeps the app info; without an app name and dump folder it logs an error.
typedef struct HINSTANCE__* HMODULE;
typedef void* (__stdcall* FARPROC_1409ECC50)();
extern "C" __declspec(dllimport) FARPROC_1409ECC50 __stdcall GetProcAddress(HMODULE hModule, const char* lpProcName);
int sub_0000000140B53CE0(HMODULE* phModule);   // 0x0000000140B53CE0

struct sub_00000001409EC690_Table;
void sub_00000001409EC690(void* pItem, int nKey, sub_00000001409EC690_Table* pTable);   // 0x00000001409EC690
void sub_00000001409EC6F0(void* pItem, int nKey, void* pUser);   // 0x00000001409EC6F0
typedef void (*Emit_1409EC880)(int nColumn, const char* szText);
struct Entry_1409EC880;
void sub_00000001409EC880(Emit_1409EC880 pfnEmit, Entry_1409EC880* pEntry);   // 0x00000001409EC880

struct ErrorOptions_1409EC130 {unsigned char kind,kindHi;unsigned short padding;unsigned code;};
struct sub_00000001409A2A10Result {void* pValue;};
struct sub_00000001409A2A10Strc {
 void* pUnk0;void* pTarget;
 sub_00000001409A2A10Result sub_00000001409A2A10(int,void*,ErrorOptions_1409EC130,void*,...); // 0x00000001409A2A10
 // iblis: differs full caller severity 2 occupies R8D, and the packed 8-byte options value is forwarded unchanged through the fifth ABI slot; the verified callee only consumes severity low byte and forwards this value.
};

typedef int (*EnableGpuCrashDumps_1409ECC50)(int nVersion, int nWatchFlags, int nFeatureFlags,
    void (*pfnCrashDump)(void*, int, sub_00000001409EC690_Table*), void (*pfnShaderDebugInfo)(void*, int, void*),
    void (*pfnDescription)(Emit_1409EC880, Entry_1409EC880*), void* pUserData);

struct AppInfo_1409ECC50
{
    const char* szName;   // 0x00
    int nVersion;   // 0x08
};

struct Aftermath_1409ECC50
{
    char unk000[0x30];
    FARPROC_1409ECC50 pfnReleaseContextHandle;   // 0x30
    FARPROC_1409ECC50 pfnSetEventMarker;   // 0x38
    FARPROC_1409ECC50 pfnGetData;   // 0x40
    FARPROC_1409ECC50 pfnGetDeviceStatus;   // 0x48
    FARPROC_1409ECC50 pfnGetPageFaultInformation;   // 0x50
    EnableGpuCrashDumps_1409ECC50 pfnEnableGpuCrashDumps;   // 0x58
    FARPROC_1409ECC50 pfnCreateDecoder;   // 0x60
    FARPROC_1409ECC50 pfnDestroyDecoder;   // 0x68
    FARPROC_1409ECC50 pfnGetBaseInfo;   // 0x70
    FARPROC_1409ECC50 pfnGetDescriptionSize;   // 0x78
    FARPROC_1409ECC50 pfnGetDescription;   // 0x80
    FARPROC_1409ECC50 pfnGenerateJSON;   // 0x88
    FARPROC_1409ECC50 pfnGetJSON;   // 0x90
    FARPROC_1409ECC50 pfnGetShaderDebugInfoIdentifier;   // 0x98
    FARPROC_1409ECC50 pfnGetShaderHash;   // 0xA0
    FARPROC_1409ECC50 pfnGetShaderDebugName;   // 0xA8
    const char* szAppName;   // 0xB0
    int nAppVersion;   // 0xB8
    void* pDumpFolder;   // 0xC0
    char unk0C8[0x160 - 0xC8];
    char aDumpState[0x1D8 - 0x160];   // 0x160
    HMODULE hLibrary;   // 0x1D8

    void sub_00000001409ECC50(const AppInfo_1409ECC50* pApp, bool bCrashDumps, void* pDumpFolder, int nFeatureFlags);
};

// 0x00000001409ECC50
void Aftermath_1409ECC50::sub_00000001409ECC50(const AppInfo_1409ECC50* pApp, bool bCrashDumps, void* pDumpFolder, int nFeatureFlags)
{
    if (!pApp->szName || !pDumpFolder)
    {
        ErrorOptions_1409EC130 options;
        options.kind = 1;
        options.kindHi = 0;
        options.code = 0;
        ((sub_00000001409A2A10Strc*)this)->sub_00000001409A2A10(2, (void*)"pmAftermath::Initialize", options,
            (void*)"Aftermath Initialization Error: You must specify an app name and directory to write crash dumps.");
        return;
    }
    if (!sub_0000000140B53CE0(&hLibrary))
    {
        pfnReleaseContextHandle = GetProcAddress(hLibrary, "GFSDK_Aftermath_ReleaseContextHandle");
        pfnSetEventMarker = GetProcAddress(hLibrary, "GFSDK_Aftermath_SetEventMarker");
        pfnGetData = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetData");
        pfnGetDeviceStatus = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetDeviceStatus");
        pfnGetPageFaultInformation = GetProcAddress(hLibrary, "GFSDK_Aftermath_GetPageFaultInformation");
        pfnEnableGpuCrashDumps = (EnableGpuCrashDumps_1409ECC50)GetProcAddress(hLibrary, "GFSDK_Aftermath_EnableGpuCrashDumps");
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
        pfnEnableGpuCrashDumps(0x209, 1, nFeatureFlags, sub_00000001409EC690, sub_00000001409EC6F0, sub_00000001409EC880, aDumpState);
    szAppName = pApp->szName;
    nAppVersion = pApp->nVersion;
    this->pDumpFolder = pDumpFolder;
}
