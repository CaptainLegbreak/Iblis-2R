// Dynamic initializer of a global object whose constructor was inlined: its lock (the slot 0x1415DC548 is
// InitializeSRWLock, as 0x14003F080 shows), then its vtable; its destructor is registered with atexit.
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BC1B0();   // 0x00000001415BC1B0
extern void* g_000000014173CB78[];   // 0x000000014173CB78
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
extern char g_0000000141D0CEC8[];   // 0x0000000141D0CEC8

// 0x0000000140041C30
void sub_0000000140041C30()
{
    InitializeSRWLock(g_0000000141D0CEC8);
    g_0000000141D0CEA0 = g_000000014173CB78;
    atexit(sub_00000001415BC1B0);
}
