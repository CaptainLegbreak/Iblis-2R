// Creates the worker with its two entry points, settles the shared state, installs the handler and leaves the lock.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DC818

void sub_0000000140ACF650();   // 0x0000000140ACF650
void sub_0000000140ACF680();   // 0x0000000140ACF680
void sub_0000000140ACFA00();   // 0x0000000140ACFA00
void* sub_0000000141434CA0(void (*pfnFirst)(), void (*pfnSecond)(), void* pReserved, int nKind, void* pContext);   // 0x0000000141434CA0
void sub_0000000140AE28B0(void* pLock);   // 0x0000000140AE28B0

extern void* g_0000000141F25D40;   // 0x0000000141F25D40
extern CRITICAL_SECTION g_0000000141F25E80;   // 0x0000000141F25E80
typedef void (*Handler_0000000140ACFB60)();
extern Handler_0000000140ACFB60 g_0000000141F25F58;   // 0x0000000141F25F58

// 0x0000000140ACFB60
void sub_0000000140ACFB60(void* pContext)
{
    g_0000000141F25D40 = sub_0000000141434CA0(sub_0000000140ACF650, sub_0000000140ACF680, 0, 3, pContext);
    sub_0000000140AE28B0(0);
    g_0000000141F25F58 = sub_0000000140ACFA00;
    LeaveCriticalSection(&g_0000000141F25E80);
}
