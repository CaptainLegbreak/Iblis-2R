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
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D33080;   // 0x0000000141D33080
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
struct Table_0000000140F15BE0;
bool sub_0000000140F15BE0(Table_0000000140F15BE0* pTable, unsigned int nIndex, void* pValue);   // 0x0000000140F15BE0
struct Service_140F799B0;
struct Registry_140F3C030
{
    Registry_140F3C030();   // 0x0000000140F3C030
};
extern Service_140F799B0* g_0000000141E0EED8;   // 0x0000000141E0EED8
struct Registry_140F799B0
{
    void* pVtbl;                            // 0x00
    char tMember[8];                        // 0x08
};
extern Registry_140F799B0* g_0000000141DEA0C0;   // 0x0000000141DEA0C0
inline void* Allocate_140F799B0(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}
// 0x0000000140F799B0
bool sub_0000000140F799B0()
{
    void* pMemory = Allocate_140F799B0(0x48);
    Service_140F799B0* pService = pMemory ? ((Service_140F799B0*)new (pMemory) Registry_140F3C030()) : nullptr;
    g_0000000141E0EED8 = pService;
    if (!pService)
        return false;
    void* pMember = g_0000000141DEA0C0->tMember;
    int nTypeId = g_0000000141D33080;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D33080 < 0)
            g_0000000141D33080 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
        nTypeId = g_0000000141D33080;
    }
    sub_0000000140F15BE0((Table_0000000140F15BE0*)pMember, nTypeId, pService);
    return true;
}
