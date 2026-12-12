// A dynamic initializer: a global lock, its (empty) destructor registered with atexit.
// The import name is unconfirmed: see NOTES.md.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLOCK* SRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9DA0();   // 0x00000001415B9DA0
extern SRWLOCK g_0000000141E2A180;   // 0x0000000141E2A180

// 0x000000014003F050
void sub_000000014003F050()
{
    InitializeSRWLock(&g_0000000141E2A180);
    atexit(sub_00000001415B9DA0);
}
