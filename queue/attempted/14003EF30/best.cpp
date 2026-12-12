// A dynamic initializer: a global lock, its (empty) destructor registered with atexit.
// The import name is unconfirmed: see NOTES.md.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLOCK* SRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9C40();   // 0x00000001415B9C40
extern SRWLOCK g_0000000141E2A0D0;   // 0x0000000141E2A0D0

// 0x000000014003EF30
void sub_000000014003EF30()
{
    InitializeSRWLock(&g_0000000141E2A0D0);
    atexit(sub_00000001415B9C40);
}
