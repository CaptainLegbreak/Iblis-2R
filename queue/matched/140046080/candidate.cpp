// A dynamic initializer: stands for the compiler's ??__E symbol of a global slim reader/writer lock, initialised
// in place, with its (empty) destructor registered with atexit.
extern "C" __declspec(dllimport) void InitializeSRWLock(void** pLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BE710();   // 0x00000001415BE710
extern void* g_0000000141E53900;   // 0x0000000141E53900

// 0x0000000140046080
void sub_0000000140046080()
{
    InitializeSRWLock(&g_0000000141E53900);
    atexit(sub_00000001415BE710);
}
