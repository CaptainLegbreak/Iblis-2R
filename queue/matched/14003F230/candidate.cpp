// Dynamic initializer for a global lock: initializes it and registers its (empty) destructor.
// The import slot 0x14154E540 is InitializeSRWLock: each object it initializes is at most 8 bytes (the
// initializers of g_0000000141D3AF00 and g_0000000141D3AF08 sit 8 bytes apart, too small for a CRITICAL_SECTION),
// and every later use calls the slot pair 0x14154E9F8 / 0x14154EA00 on the same object around a critical region,
// the acquire / release pattern of a slim reader/writer lock.
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152B750();   // 0x000000014152B750
struct _RTL_SRWLOCK;
extern _RTL_SRWLOCK g_0000000141D3AF00;   // 0x0000000141D3AF00

// 0x000000014003F230
void sub_000000014003F230()
{
    InitializeSRWLock(&g_0000000141D3AF00);
    atexit(sub_000000014152B750);
}
