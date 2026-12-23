// Dynamic initializer for a global lock: initializes it and registers its (empty) destructor.
// The import slot 0x1415DC548 is InitializeSRWLock: each object it initializes is at most 8 bytes (the
// initializers of g_0000000141E2A1B0 and g_0000000141E2A1B8 sit 8 bytes apart, too small for a CRITICAL_SECTION),
// and every later use calls the slot pair 0x1415DCA10 / 0x1415DCA18 on the same object around a critical region,
// the acquire / release pattern of a slim reader/writer lock.
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9EF0();   // 0x00000001415B9EF0
struct _RTL_SRWLOCK;
extern _RTL_SRWLOCK g_0000000141E2A1B0;   // 0x0000000141E2A1B0

// 0x000000014003F2E0
void sub_000000014003F2E0()
{
    InitializeSRWLock(&g_0000000141E2A1B0);
    atexit(sub_00000001415B9EF0);
}
