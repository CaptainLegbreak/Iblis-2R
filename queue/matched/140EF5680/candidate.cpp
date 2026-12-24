// Creates the global service object and registers it under its lazily numbered type id with the registry;
// returns false when it cannot be created.
#include <new>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141DCBDF0;   // 0x0000000141DCBDF0
extern int g_0000000141CFAE94;   // 0x0000000141CFAE94
extern int g_0000000141C43E60;   // 0x0000000141C43E60
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
struct Table_0000000140E918B0;
bool sub_0000000140E918B0(Table_0000000140E918B0* pTable, unsigned int nIndex, void* pValue);   // 0x0000000140E918B0
struct Service_140EF5680;
struct Registry_140EB7D00
{
    Registry_140EB7D00();   // 0x0000000140EB7D00
};
extern Service_140EF5680* g_0000000141D1FCA8;   // 0x0000000141D1FCA8
struct Registry_140EF5680
{
    void* pVtbl;                            // 0x00
    char tMember[8];                        // 0x08
};
extern Registry_140EF5680* g_0000000141CFAEB8;   // 0x0000000141CFAEB8
inline void* Allocate_140EF5680(unsigned long long nSize)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}
// 0x0000000140EF5680
bool sub_0000000140EF5680()
{
    void* pMemory = Allocate_140EF5680(0x48);
    Service_140EF5680* pService = pMemory ? ((Service_140EF5680*)new (pMemory) Registry_140EB7D00()) : nullptr;
    g_0000000141D1FCA8 = pService;
    if (!pService)
        return false;
    void* pMember = g_0000000141CFAEB8->tMember;
    int nTypeId = g_0000000141C43E60;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C43E60 < 0)
            g_0000000141C43E60 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
        nTypeId = g_0000000141C43E60;
    }
    sub_0000000140E918B0((Table_0000000140E918B0*)pMember, nTypeId, pService);
    return true;
}
