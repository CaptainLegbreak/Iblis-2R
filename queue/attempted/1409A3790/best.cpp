// The pm renderer's factory: the shared device part with its default settings and nine empty tables, the factory's own
// lists, then the Windows version, read from ntdll because GetVersionEx answers with the manifest's.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

typedef struct HINSTANCE__* HMODULE;
typedef long long (__stdcall *FARPROC)();
extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryW(const wchar_t* szFile);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* szName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE hModule);

struct OSVERSIONINFOEXW
{
    unsigned int dwOSVersionInfoSize;       // 0x000
    unsigned int dwMajorVersion;            // 0x004
    unsigned int dwMinorVersion;            // 0x008
    unsigned int dwBuildNumber;             // 0x00C
    unsigned int dwPlatformId;              // 0x010
    wchar_t szCSDVersion[128];              // 0x014
    unsigned short wServicePackMajor;       // 0x114
    unsigned short wServicePackMinor;
    unsigned short wSuiteMask;
    unsigned char wProductType;
    unsigned char wReserved;
};
typedef long (__stdcall *RtlGetVersion_t)(OSVERSIONINFOEXW* pVersion);
long __stdcall sub_00000001409A3770(OSVERSIONINFOEXW* pVersion);   // 0x00000001409A3770

struct Unk1409AA1F0
{
    void* aData[6];
    Unk1409AA1F0();   // 0x00000001409AA1F0
};
extern const char g_0000000141675D18[];   // 0x0000000141675D18
extern const char g_00000001416765F0[];   // 0x00000001416765F0
extern const char g_0000000141675E10[];   // 0x0000000141675E10
extern const char g_00000001416764F8[];   // 0x00000001416764F8
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Hooks_1409A3790
{
    void* pAllocator;                       // 0x00
    void* pLog;                             // 0x08
};
// What every device object starts with.
struct Device_1409A3790
{
    const void* pVtbl;                      // 0x00
    Device_1409A3790* pDevice;              // 0x08
    void* pAllocator;                       // 0x10
    void* pLog;                             // 0x18

    Device_1409A3790(const Hooks_1409A3790& t) : pVtbl(g_0000000141675D18), pDevice(nullptr), pAllocator(t.pAllocator), pLog(t.pLog) { pDevice = this; }
};
struct Settings_1409A3790
{
    void* p20;
    void* p28;
    unsigned char n30;
    int n34;
    int n38;
    int n3C;
    bool b40;
    int n44;
    bool b48;
    void* p50;
    int n58;
    void* p60;
    int n68;
    char pad6C[4];
    int n70;
    char pad74[4];
    bool b78;
    bool b79;
    void* p80;
    int n88;
    char pad8C[4];
    int n90;
    void* p98;
    bool bA0;
    char padA1[7];
    int nA8;
    bool bAC;
    int nB0;
    bool bB4;
    bool bB5;
    int nB8;

    Settings_1409A3790()
        : p20(nullptr), p28(nullptr), n30(2), n34(0), n38(0), n3C(0), b40(false), n44(3), b48(false), p50(nullptr), n58(0), p60(nullptr), n68(0),
          n70(0), b78(true), b79(false), p80(nullptr), n88(0), n90(0), p98(nullptr), bA0(false), nA8(0x800000), bAC(true), nB0(0), bB4(false),
          bB5(false), nB8(0x20000)
    {
    }
};
struct Step1_1409A3790 : Device_1409A3790
{
    Step1_1409A3790(const Hooks_1409A3790& t) : Device_1409A3790(t) { pVtbl = g_00000001416765F0; }
};
struct DeviceImpl_1409A3790 : Step1_1409A3790
{
    Settings_1409A3790 tSettings;           // 0x020
    Unk1409AA1F0 aTables[9];                // 0x0C0

    DeviceImpl_1409A3790(const Hooks_1409A3790& t) : Step1_1409A3790(t) {}
};
struct Child_1409A3790
{
    const void* pVtbl;                      // 0x00
    Device_1409A3790* pDevice;              // 0x08
    void* pAllocator;                       // 0x10
    void* pLog;                             // 0x18

    Child_1409A3790(Device_1409A3790* p) : pVtbl(g_0000000141645A60), pDevice(p), pAllocator(p->pAllocator), pLog(p->pLog) {}
};
struct Array_1409A3790
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    Array_1409A3790() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
};
enum WindowsVersion { WINDOWS_UNKNOWN = 1, WINDOWS_7, WINDOWS_8, WINDOWS_8_1, WINDOWS_10, WINDOWS_NEWER };
struct SystemInfo_1409A3790
{
    int nVersion;                           // 0x00
    unsigned int nBuild;                    // 0x04

    SystemInfo_1409A3790() : nVersion(WINDOWS_UNKNOWN), nBuild(0) {}
};
struct Owner_1409A3790;
struct Cache_1409A3790 : Child_1409A3790
{
    Owner_1409A3790* pOwner;                // 0x20
    void* p28;
    void* p30;
    void* p38;
    bool b40;
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    void* p68;
    void* p70;
    void* p78;
    bool b80;
    void* p88;
    void* p90;
    void* p98;
    void* pA0;
    void* pA8;
    void* pB0;
    void* pB8;
    void* pC0;
    void* pC8;
    void* pD0;
    bool bD8;
    char padD9[0x100 - 0xD9];
    void* pTail;

    Cache_1409A3790(Device_1409A3790* pDeviceIn, Owner_1409A3790* pOwnerIn)
        : Child_1409A3790(pDeviceIn), pOwner(pOwnerIn), p28(nullptr), p30(nullptr), p38(nullptr), b40(false), p48(nullptr), p50(nullptr), p58(nullptr), p60(nullptr), p68(nullptr), p70(nullptr), p78(nullptr), b80(false), p88(nullptr), p90(nullptr), p98(nullptr), pA0(nullptr), pA8(nullptr), pB0(nullptr), pB8(nullptr), pC0(nullptr), pC8(nullptr), pD0(nullptr), bD8(false),
          pTail(nullptr)
    {
        pVtbl = g_00000001416764F8;
    }
};
struct Step2_1409A3790 : DeviceImpl_1409A3790
{
    Step2_1409A3790(const Hooks_1409A3790& t) : DeviceImpl_1409A3790(t) { pVtbl = g_0000000141675E10; }
};
struct Owner_1409A3790 : Step2_1409A3790
{
    Array_1409A3790 tList;                  // 0x270
    SystemInfo_1409A3790 tSystem;           // 0x288
    void* pHookAllocator;                   // 0x290
    Cache_1409A3790 tCache;                 // 0x298

    Owner_1409A3790(const Hooks_1409A3790& t);
};

inline void ReadWindowsVersion(SystemInfo_1409A3790& tSystem)
{
    const HMODULE hModule = LoadLibraryW(L"ntdll.dll");
    RtlGetVersion_t pfnGetVersion = hModule ? (RtlGetVersion_t)GetProcAddress(hModule, "RtlGetVersion") : nullptr;
    if (!pfnGetVersion)
        pfnGetVersion = sub_00000001409A3770;
    OSVERSIONINFOEXW tVersion = {};
    tVersion.dwOSVersionInfoSize = sizeof(tVersion);
    pfnGetVersion(&tVersion);
    if (tVersion.dwPlatformId == 2 && tVersion.dwMajorVersion >= 6)
    {
        if (tVersion.dwMajorVersion == 6 && tVersion.dwMinorVersion == 1)
            tSystem.nVersion = WINDOWS_7;
        else if (tVersion.dwMajorVersion == 6 && tVersion.dwMinorVersion == 2)
            tSystem.nVersion = WINDOWS_8;
        else if (tVersion.dwMajorVersion == 6 && tVersion.dwMinorVersion == 3)
            tSystem.nVersion = WINDOWS_8_1;
        else if (tVersion.dwMajorVersion == 6 && tVersion.dwMinorVersion == 4)
            tSystem.nVersion = WINDOWS_10;
        else if (tVersion.dwMajorVersion == 10 && tVersion.dwMinorVersion == 0)
            tSystem.nVersion = WINDOWS_10;
        else
            tSystem.nVersion = WINDOWS_NEWER;
    }
    tSystem.nBuild = tVersion.dwBuildNumber;
    if (hModule)
        FreeLibrary(hModule);
}

// 0x00000001409A3790
Owner_1409A3790::Owner_1409A3790(const Hooks_1409A3790& t)
    : Step2_1409A3790(t), pHookAllocator(t.pAllocator), tCache(pDevice, this)
{
    ReadWindowsVersion(tSystem);
}
