// Loads the SSPI library (security.dll on Windows NT 4.0, secur32.dll elsewhere) once and fetches its dispatch table
// through InitSecurityInterfaceA. Returns 0 on success, 2 on failure.
struct HINSTANCE__;
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* pName);

bool sub_0000000140B267F0(int nMajor, int nMinor, int nPlatform, int nCondition);   // 0x0000000140B267F0
HINSTANCE__* sub_0000000140B06860(const char* pName);   // 0x0000000140B06860

struct sub_140B31CA0_Funcs;
typedef sub_140B31CA0_Funcs* (*InitSecurityInterfaceFn)();

extern void* g_0000000141CFBEC0;   // 0x0000000141CFBEC0
extern sub_140B31CA0_Funcs* g_0000000141CFBEB8;   // 0x0000000141CFBEB8

// 0x0000000140B26630
int sub_0000000140B26630()
{
    if (!g_0000000141CFBEC0)
    {
        // libcurl's Curl_sspi_global_init asks for version 4.0 of PLATFORM_WINNT (2), VERSION_EQUAL (2)
        if (sub_0000000140B267F0(4, 0, 2, 2))
            g_0000000141CFBEC0 = sub_0000000140B06860("security.dll");
        else
            g_0000000141CFBEC0 = sub_0000000140B06860("secur32.dll");
        if (!g_0000000141CFBEC0)
            return 2;
        InitSecurityInterfaceFn pInit = (InitSecurityInterfaceFn)GetProcAddress(g_0000000141CFBEC0, "InitSecurityInterfaceA");
        if (!pInit)
            return 2;
        g_0000000141CFBEB8 = pInit();
        if (!g_0000000141CFBEB8)
            return 2;
    }
    return 0;
}
