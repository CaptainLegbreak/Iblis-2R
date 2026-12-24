extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct SystemInfo_140B4EE90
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
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo_140B4EE90*);
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, unsigned long long dwSize, unsigned long flAllocationType, unsigned long flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned long long dwSize, unsigned long dwFreeType);
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* lpAddress, unsigned long long dwSize, unsigned long flNewProtect, unsigned long* lpflOldProtect);

typedef void* (*Realloc_0000000140FBD9C0)(void*, unsigned long long, unsigned long long, int);
typedef void* (*AllocHook_140772820)(unsigned long long, unsigned long long, int);
typedef void (*Hook20_140775150)(void*, void*, int, int);
typedef void (*Free_00000001405A5060)(void*, int);
typedef void* (*SysAlloc_140775150)(unsigned long long, int);
typedef void (*SysFree_140775150)(void*);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
extern Hook20_140775150 g_0000000141CF8058;   // 0x0000000141CF8058
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
extern SysAlloc_140775150 g_00000001418A8128;   // 0x00000001418A8128
extern void* g_00000001418A7B48;   // 0x00000001418A7B48
extern SysFree_140775150 gpfn_00000001418A81B8;   // 0x00000001418A81B8
extern volatile long g_0000000141D3AF58;   // 0x0000000141D3AF58
extern volatile long g_0000000141D3AF5C;   // 0x0000000141D3AF5C
extern volatile long g_0000000141D3AF60;   // 0x0000000141D3AF60
extern volatile long g_0000000141D3AF64;   // 0x0000000141D3AF64
extern volatile long g_0000000141D3AF68;   // 0x0000000141D3AF68
extern volatile long g_0000000141D3AF6C;   // 0x0000000141D3AF6C
extern unsigned int g_0000000141E0CD80;   // 0x0000000141E0CD80
extern unsigned int g_0000000141E0AECC;   // 0x0000000141E0AECC

// The memory hooks the game hands to the allocator at start-up.
struct MemoryHooks_140775150
{
    void* pUnknown00;                       // 0x00
    SysAlloc_140775150 pAlloc;              // 0x08
    void* pRealloc;                         // 0x10
    SysFree_140775150 pFree;                // 0x18
    Hook20_140775150 pHook20;               // 0x20
    AllocHook_140772820 pAlloc28;               // 0x28
    Realloc_0000000140FBD9C0 pRealloc30;           // 0x30
    Free_00000001405A5060 pFree38;                 // 0x38
};

// Installs the memory hooks, resets the allocator's counters, works out the page size (rounded up to a power of two)
// and checks whether a page can be made executable.
// 0x0000000140775150
bool sub_0000000140775150(void* pUnused, const MemoryHooks_140775150* pHooks)
{
    g_0000000141CF8060 = pHooks->pAlloc28;
    g_0000000141CF8050 = pHooks->pRealloc30;
    g_0000000141CF8068 = pHooks->pFree38;
    g_0000000141CF8058 = pHooks->pHook20;
    if (pHooks->pAlloc)
    {
        g_00000001418A8128 = pHooks->pAlloc;
        g_00000001418A7B48 = pHooks->pRealloc;
        gpfn_00000001418A81B8 = pHooks->pFree;
    }
    _InterlockedExchange(&g_0000000141D3AF68, 0);
    _InterlockedExchange(&g_0000000141D3AF64, 0);
    _InterlockedExchange(&g_0000000141D3AF5C, 0);
    _InterlockedExchange(&g_0000000141D3AF6C, 0);
    _InterlockedExchange(&g_0000000141D3AF60, 0);
    _InterlockedExchange(&g_0000000141D3AF58, 0);
    SystemInfo_140B4EE90 tInfo;
    GetSystemInfo(&tInfo);
    unsigned int nSize = tInfo.dwPageSize - 1;
    for (unsigned int nShift = 1; nShift < 32; nShift += nShift)
        nSize |= nSize >> nShift;
    unsigned int nPageSize = nSize + 1;
    g_0000000141E0CD80 = 3;
    g_0000000141E0AECC = nPageSize;
    void* pPage = VirtualAlloc(nullptr, nPageSize, 0x3000, 4);
    if (pPage)
    {
        unsigned long nOldProtect;
        if (VirtualProtect(pPage, g_0000000141E0AECC, 0x10, &nOldProtect))
            g_0000000141E0CD80 |= 4;
        VirtualFree(pPage, 0, 0x8000);
    }
    return true;
}
