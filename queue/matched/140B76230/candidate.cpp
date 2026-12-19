struct HINSTANCE__;
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* hModule);
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Curl_ssl: the TLS backend's function table.
struct Table140B8C3A0
{
    void* apUnused[5];              // 0x00
    void (*pfnCleanup)();           // 0x28
};

extern unsigned int g_0000000141F264A8;   // 0x0000000141F264A8
extern long g_0000000141F264AC;   // 0x0000000141F264AC
extern HINSTANCE__* g_0000000141F264B0;   // 0x0000000141F264B0
extern void* g_0000000141DEB0D0;   // 0x0000000141DEB0D0
struct sub_140BABC10_Funcs;
extern sub_140BABC10_Funcs* g_0000000141DEB0E8;   // 0x0000000141DEB0E8
extern void* g_0000000141DEB0F0;   // 0x0000000141DEB0F0
extern bool g_0000000141F17F06;   // 0x0000000141F17F06
extern Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608

inline void Curl_ssl_cleanup()
{
    if (g_0000000141F17F06)
    {
        g_0000000141998608->pfnCleanup();
        g_0000000141F17F06 = false;
    }
}

inline void Curl_win32_cleanup(long nInitFlags)
{
    if (g_0000000141F264B0)
    {
        FreeLibrary(g_0000000141F264B0);
        g_0000000141F264B0 = nullptr;
        g_0000000141DEB0D0 = nullptr;
    }
    if (g_0000000141DEB0F0)
    {
        FreeLibrary((HINSTANCE__*)g_0000000141DEB0F0);
        g_0000000141DEB0F0 = nullptr;
        g_0000000141DEB0E8 = nullptr;
    }
    if (nInitFlags & 2)
    {
        WSACleanup();
    }
}

// libcurl's curl_global_cleanup.
// 0x140B76230
void sub_0000000140B76230()
{
    if (!g_0000000141F264A8)
    {
        return;
    }
    if (--g_0000000141F264A8)
    {
        return;
    }
    Curl_ssl_cleanup();
    Curl_win32_cleanup(g_0000000141F264AC);
    g_0000000141F264AC = 0;
}
