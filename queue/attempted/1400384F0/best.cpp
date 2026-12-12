// A dynamic initializer: a global lock, its (empty) destructor registered with atexit.
// The import name is unconfirmed: see NOTES.md.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLOCK* SRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B60B0();   // 0x00000001415B60B0
extern SRWLOCK g_0000000141E28F10;   // 0x0000000141E28F10

// 0x00000001400384F0
void sub_00000001400384F0()
{
    InitializeSRWLock(&g_0000000141E28F10);
    atexit(sub_00000001415B60B0);
}
