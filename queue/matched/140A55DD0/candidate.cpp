// Creates the worker with its two entry points, settles the shared state, installs the handler and leaves the lock.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154E858

void sub_0000000140A558C0();   // 0x0000000140A558C0
void sub_0000000140A558F0();   // 0x0000000140A558F0
void sub_0000000140A55C70();   // 0x0000000140A55C70
void* _uhash_create(void (*pfnFirst)(), void (*pfnSecond)(), void* pReserved, int nKind, void* pContext);   // 0x00000001413A5E70
void sub_0000000140A68B20(void* pLock);   // 0x0000000140A68B20

extern void* g_0000000141E36AD0;   // 0x0000000141E36AD0
extern CRITICAL_SECTION g_0000000141E36C10;   // 0x0000000141E36C10
typedef void (*Handler_0000000140A55DD0)();
extern Handler_0000000140A55DD0 g_0000000141E36CE8;   // 0x0000000141E36CE8

// 0x0000000140A55DD0
void sub_0000000140A55DD0(void* pContext)
{
    g_0000000141E36AD0 = _uhash_create(sub_0000000140A558C0, sub_0000000140A558F0, 0, 3, pContext);
    sub_0000000140A68B20(0);
    g_0000000141E36CE8 = sub_0000000140A55C70;
    LeaveCriticalSection(&g_0000000141E36C10);
}
