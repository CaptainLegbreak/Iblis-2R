extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct SystemInfo_140BC9230
{
    unsigned short wProcessorArchitecture;  // 0x00
    unsigned short wReserved;               // 0x02
    unsigned long dwPageSize;               // 0x04
    void* lpMinimumApplicationAddress;      // 0x08
    void* lpMaximumApplicationAddress;      // 0x10
    unsigned long long dwActiveProcessorMask; // 0x18
    unsigned long dwNumberOfProcessors;     // 0x20
    unsigned long dwProcessorType;          // 0x24
    unsigned long dwAllocationGranularity;  // 0x28
    unsigned short wProcessorLevel;         // 0x2C
    unsigned short wProcessorRevision;      // 0x2E
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo_140BC9230*);
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, unsigned long long dwSize, unsigned long flAllocationType, unsigned long flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned long long dwSize, unsigned long dwFreeType);
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* lpAddress, unsigned long long dwSize, unsigned long flNewProtect, unsigned long* lpflOldProtect);

typedef void* (*Realloc_0000000141041C90)(void*, unsigned long long, unsigned long long, int);
typedef void* (*AllocHook_1407E3940)(unsigned long long, unsigned long long, int);
typedef void (*sub_00000001407E2F40Fn)(void*, void*, int, int);
typedef void (*Free_0000000140614050)(void*, int);
typedef void* (*AllocFn_1407E2F70)(unsigned long long, int);
typedef void (*SysFree_1407E6270)(void*);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
extern sub_00000001407E2F40Fn g_0000000141DE7270;   // 0x0000000141DE7270
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
extern AllocFn_1407E2F70 g_0000000141997268;   // 0x0000000141997268
extern void* g_0000000141996908;   // 0x0000000141996908
extern SysFree_1407E6270 gpfn_00000001419972F8;   // 0x00000001419972F8
extern volatile long g_0000000141E2A208;   // 0x0000000141E2A208
extern volatile long g_0000000141E2A20C;   // 0x0000000141E2A20C
extern volatile long g_0000000141E2A210;   // 0x0000000141E2A210
extern volatile long g_0000000141E2A214;   // 0x0000000141E2A214
extern volatile long g_0000000141E2A218;   // 0x0000000141E2A218
extern volatile long g_0000000141E2A21C;   // 0x0000000141E2A21C
extern unsigned int g_0000000141EFBFF0;   // 0x0000000141EFBFF0
// iblis: differs a set of flag bits, so unsigned
extern unsigned int g_0000000141EFA13C;   // 0x0000000141EFA13C
// iblis: differs the page size, passed on as an unsigned size (an int would be sign-extended)

// The memory hooks the game hands to the allocator at start-up.
struct MemoryHooks_1407E6270
{
    void* pUnknown00;                       // 0x00
    AllocFn_1407E2F70 pAlloc;              // 0x08
    void* pRealloc;                         // 0x10
    SysFree_1407E6270 pFree;                // 0x18
    sub_00000001407E2F40Fn pHook20;               // 0x20
    AllocHook_1407E3940 pAlloc28;               // 0x28
    Realloc_0000000141041C90 pRealloc30;           // 0x30
    Free_0000000140614050 pFree38;                 // 0x38
};

// Installs the memory hooks, resets the allocator's counters, works out the page size (rounded up to a power of two)
// and checks whether a page can be made executable.
// 0x00000001407E6270
bool sub_00000001407E6270(void* pUnused, const MemoryHooks_1407E6270* pHooks)
{
    g_0000000141DE7268 = pHooks->pAlloc28;
    g_0000000141DE7260 = pHooks->pRealloc30;
    g_0000000141DE7278 = pHooks->pFree38;
    g_0000000141DE7270 = pHooks->pHook20;
    if (pHooks->pAlloc)
    {
        g_0000000141997268 = pHooks->pAlloc;
        g_0000000141996908 = pHooks->pRealloc;
        gpfn_00000001419972F8 = pHooks->pFree;
    }
    _InterlockedExchange(&g_0000000141E2A218, 0);
    _InterlockedExchange(&g_0000000141E2A214, 0);
    _InterlockedExchange(&g_0000000141E2A20C, 0);
    _InterlockedExchange(&g_0000000141E2A21C, 0);
    _InterlockedExchange(&g_0000000141E2A210, 0);
    _InterlockedExchange(&g_0000000141E2A208, 0);
    SystemInfo_140BC9230 tInfo;
    GetSystemInfo(&tInfo);
    unsigned int nSize = tInfo.dwPageSize - 1;
    for (unsigned int nShift = 1; nShift < 32; nShift += nShift)
        nSize |= nSize >> nShift;
    unsigned int nPageSize = nSize + 1;
    g_0000000141EFBFF0 = 3;
    g_0000000141EFA13C = nPageSize;
    void* pPage = VirtualAlloc(nullptr, nPageSize, 0x3000, 4);
    if (pPage)
    {
        unsigned long nOldProtect;
        if (VirtualProtect(pPage, g_0000000141EFA13C, 0x10, &nOldProtect))
            g_0000000141EFBFF0 |= 4;
        VirtualFree(pPage, 0, 0x8000);
    }
    return true;
}
