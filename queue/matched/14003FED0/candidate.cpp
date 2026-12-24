// Dynamic initializer of a global object whose constructor was inlined: its lock (the slot 0x14154E540 is
// InitializeSRWLock, as 0x14003EFD0 shows), then its vtable; its destructor is registered with atexit.
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152C6E0();   // 0x000000014152C6E0
extern void* g_000000014164FF08[];   // 0x000000014164FF08
extern void** g_0000000141C1C3F0;   // 0x0000000141C1C3F0
struct _RTL_SRWLOCK;
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

// 0x000000014003FED0
void sub_000000014003FED0()
{
    InitializeSRWLock(&g_0000000141C1C418);
    g_0000000141C1C3F0 = g_000000014164FF08;
    atexit(sub_000000014152C6E0);
}
