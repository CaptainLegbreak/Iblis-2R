// A dynamic initializer: a global lock, its (empty) destructor registered with atexit.
// The import name is unconfirmed: see NOTES.md.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLOCK* SRWLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B8F30();   // 0x00000001415B8F30
extern SRWLOCK g_0000000141E29058;   // 0x0000000141E29058

// 0x0000000140039730
void sub_0000000140039730()
{
    InitializeSRWLock(&g_0000000141E29058);
    atexit(sub_00000001415B8F30);
}
