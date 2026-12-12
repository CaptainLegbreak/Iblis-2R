// Dynamic initializer for a global critical section followed by two zeroed ints; registers the destructor.
// The import slot 0x1415DC8B8 is InitializeCriticalSection: it takes one pointer, and every object it initializes
// is 0x28 bytes (sizeof(CRITICAL_SECTION) on x64): here the next field sits at +0x28, and in other callers the
// objects it initializes lie 0x28 apart or are followed by a field 0x28 further on.
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BA800();   // 0x00000001415BA800
struct Locked14003F8E0
{
    char aCriticalSection[0x28];   // +0x00
    int nFirst;                    // +0x28
    int nSecond;                   // +0x2C
};
extern Locked14003F8E0 g_0000000141E4B090;   // 0x0000000141E4B090

// 0x000000014003F8E0
void sub_000000014003F8E0()
{
    InitializeCriticalSection(g_0000000141E4B090.aCriticalSection);
    g_0000000141E4B090.nFirst = 0;
    g_0000000141E4B090.nSecond = 0;
    atexit(sub_00000001415BA800);
}
