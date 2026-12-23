// Dynamic initializer of a global object whose constructor was inlined: its lock (the slot 0x1415DC548 is
// InitializeSRWLock, as 0x14003F080 shows), then its vtable; its destructor is registered with atexit.
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BAE80();   // 0x00000001415BAE80
extern void* g_000000014173CB78[];   // 0x000000014173CB78
extern void** g_0000000141D0B5C0;   // 0x0000000141D0B5C0
struct _RTL_SRWLOCK;
extern _RTL_SRWLOCK g_0000000141D0B5E8;   // 0x0000000141D0B5E8

// 0x000000014003FF80
void sub_000000014003FF80()
{
    InitializeSRWLock(&g_0000000141D0B5E8);
    g_0000000141D0B5C0 = g_000000014173CB78;
    atexit(sub_00000001415BAE80);
}
