// A dynamic initializer: stands for the compiler's ??__E symbol of a global slim reader/writer lock, initialised
// in place, with its (empty) destructor registered with atexit.
extern "C" __declspec(dllimport) void InitializeSRWLock(void** pLock);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152FF60();   // 0x000000014152FF60
extern void* g_0000000141D64548;   // 0x0000000141D64548

// 0x0000000140045FA0
void sub_0000000140045FA0()
{
    InitializeSRWLock(&g_0000000141D64548);
    atexit(sub_000000014152FF60);
}
