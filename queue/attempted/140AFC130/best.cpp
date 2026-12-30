// lib/easy.c of libcurl 7.75.0 (curl licence, Copyright Daniel Stenberg and contributors): global_init, with Curl_ssl_init and
// Curl_win32_init (lib/system_win32.c) as the compiler inlined them; cut to what the function needs.
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long long size_t;

struct WSAData
{
    WORD wVersion;
    WORD wHighVersion;
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char* lpVendorInfo;
    char szDescription[257];
    char szSystemStatus[129];
};
struct HINSTANCE__;
typedef HINSTANCE__* HMODULE;
typedef long long (__stdcall* FARPROC)();

extern "C" __declspec(dllimport) int __stdcall WSAStartup(WORD wVersionRequired, WSAData* pData);
extern "C" __declspec(dllimport) int __stdcall WSACleanup();
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* szName);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* pFrequency);
extern "C" void* __cdecl malloc(size_t nSize);   // 0x00000001414F7728
// iblis: differs the C runtime's own prototype
extern "C" void __cdecl free(void* p);   // 0x00000001414E8158
// iblis: differs the C runtime's own prototype
extern "C" void* __cdecl realloc(void* p, size_t nSize);   // 0x00000001414E8150
// iblis: differs the C runtime's own prototype
extern "C" void* __cdecl calloc(size_t nCount, size_t nSize);   // 0x00000001414F9E9C
// iblis: differs the C runtime's own prototype
extern "C" char* __cdecl _strdup(const char* sz);   // 0x00000001415066E8

typedef int CURLcode;
#define CURLE_OK 0
#define CURLE_FAILED_INIT 2
#define CURL_GLOBAL_ALL 3

typedef void* (*curl_malloc_callback)(size_t);
typedef void (*curl_free_callback)(void*);
typedef void* (*curl_realloc_callback)(void*, size_t);
typedef char* (*curl_strdup_callback)(const char*);
typedef void* (*curl_calloc_callback)(size_t, size_t);
typedef unsigned int (__stdcall* IF_NAMETOINDEX_FN)(const char*);

// The part of libcurl's table of a TLS backend that this function needs.
struct Table140B8C3A0
{
    void* apUnused[4];                      // 0x00
    int (*init)();                          // 0x20
};

extern unsigned int g_0000000141E37238;                 // 0x0000000141E37238
extern long g_0000000141E3723C;                         // 0x0000000141E3723C
extern curl_malloc_callback gpfn_00000001418A8548;      // 0x00000001418A8548
extern curl_free_callback gpfn_00000001418A86E8;        // 0x00000001418A86E8
extern curl_realloc_callback gpfn_00000001418A85F8;     // 0x00000001418A85F8
extern curl_strdup_callback gpfn_00000001418A8DF8;      // 0x00000001418A8DF8
extern curl_calloc_callback g_00000001418A92D8;         // 0x00000001418A92D8
extern bool g_0000000141E28C96;                         // 0x0000000141E28C96
extern Table140B8C3A0* g_00000001418A9348;          // 0x00000001418A9348
extern HMODULE g_0000000141E37240;                      // 0x0000000141E37240
extern IF_NAMETOINDEX_FN g_0000000141CFBEA0;            // 0x0000000141CFBEA0
extern bool g_0000000142533680;                         // 0x0000000142533680
extern long long g_0000000142533678;      // 0x0000000142533678
#define initialized g_0000000141E37238
#define init_flags g_0000000141E3723C
#define init_ssl g_0000000141E28C96
#define Curl_ssl g_00000001418A9348
#define s_hIphlpapiDll g_0000000141E37240
#define Curl_if_nametoindex g_0000000141CFBEA0
#define Curl_isVistaOrGreater g_0000000142533680
#define Curl_freq g_0000000142533678

// Curl_sspi_global_init
CURLcode sub_0000000140B26630();                        // 0x0000000140B26630
// iblis: differs libcurl's Curl_sspi_global_init(void) returns its error code, tested here
// Curl_load_library
HMODULE sub_0000000140B06860(const char* szName);       // 0x0000000140B06860
bool sub_0000000140B267F0(int nMajor, int nMinor, int nPlatform, int nComparison);   // 0x0000000140B267F0

static __forceinline int Curl_ssl_init()
{
    // make sure this is only done once
    if (init_ssl)
        return 1;
    init_ssl = true;    // never again
    return Curl_ssl->init();
}

static __forceinline CURLcode Curl_win32_init()
{
    // CURL_GLOBAL_WIN32 is set in every caller's flags
    {
        WORD wVersionRequested;
        WSAData wsaData;
        int res;

        wVersionRequested = 0x0202;
        res = WSAStartup(wVersionRequested, &wsaData);
        if (res != 0)
            return CURLE_FAILED_INIT;

        if ((BYTE)wsaData.wVersion != (BYTE)wVersionRequested || (BYTE)(wsaData.wVersion >> 8) != (BYTE)(wVersionRequested >> 8))
        {
            WSACleanup();
            return CURLE_FAILED_INIT;
        }
    }
    {
        CURLcode result = sub_0000000140B26630();
        if (result)
            return result;
    }

    s_hIphlpapiDll = sub_0000000140B06860("iphlpapi.dll");
    if (s_hIphlpapiDll)
    {
        IF_NAMETOINDEX_FN pIfNameToIndex = (IF_NAMETOINDEX_FN)GetProcAddress(s_hIphlpapiDll, "if_nametoindex");
        if (pIfNameToIndex)
            Curl_if_nametoindex = pIfNameToIndex;
    }

    if (sub_0000000140B267F0(6, 0, 2, 3))
        Curl_isVistaOrGreater = true;
    else
        Curl_isVistaOrGreater = false;

    QueryPerformanceFrequency(&Curl_freq);
    return CURLE_OK;
}

// 0x0000000140AFC130
CURLcode sub_0000000140AFC130(long nFlags, bool bMemoryFunctions)
{
    if (initialized++)
        return CURLE_OK;

    if (bMemoryFunctions)
    {
        // Setup the default memory functions here (again)
        gpfn_00000001418A8548 = (curl_malloc_callback)malloc;
        gpfn_00000001418A86E8 = (curl_free_callback)free;
        gpfn_00000001418A85F8 = (curl_realloc_callback)realloc;
        gpfn_00000001418A8DF8 = (curl_strdup_callback)_strdup;
        g_00000001418A92D8 = (curl_calloc_callback)calloc;
    }

    if (!Curl_ssl_init())
        goto fail;

    if (Curl_win32_init())
        goto fail;

    init_flags = CURL_GLOBAL_ALL;   // nFlags, which is this in every caller
    return CURLE_OK;

fail:
    initialized--;                  // undo the increase
    return CURLE_FAILED_INIT;
}
