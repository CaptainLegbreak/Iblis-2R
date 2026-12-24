// Dynamic initializer of a global object whose constructor was inlined: its lock (the slot 0x14154E540 is
// InitializeSRWLock, as 0x14003EFD0 shows), then its vtable; its destructor is registered with atexit.
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152DA10();   // 0x000000014152DA10
extern void* g_000000014164FF08[];   // 0x000000014164FF08
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
extern char g_0000000141C1DCF8[];   // 0x0000000141C1DCF8

// 0x0000000140041B80
void sub_0000000140041B80()
{
    InitializeSRWLock(g_0000000141C1DCF8);
    g_0000000141C1DCD0 = g_000000014164FF08;
    atexit(sub_000000014152DA10);
}
