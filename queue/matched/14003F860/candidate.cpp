// Dynamic initializer for a global critical section followed by two zeroed ints; registers the destructor.
// The import slot 0x14154E880 is InitializeCriticalSection: it takes one pointer, and every object it initializes
// is 0x28 bytes (sizeof(CRITICAL_SECTION) on x64): here the next field sits at +0x28, and in other callers the
// objects it initializes lie 0x28 apart or are followed by a field 0x28 further on.
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152C0D0();   // 0x000000014152C0D0
struct Locked14003F910
{
    char aCriticalSection[0x28];   // +0x00
    int nFirst;                    // +0x28
    int nSecond;                   // +0x2C
};
extern Locked14003F910 g_0000000141D5BD80;   // 0x0000000141D5BD80

// 0x000000014003F860
void sub_000000014003F860()
{
    InitializeCriticalSection(g_0000000141D5BD80.aCriticalSection);
    g_0000000141D5BD80.nFirst = 0;
    g_0000000141D5BD80.nSecond = 0;
    atexit(sub_000000014152C0D0);
}
