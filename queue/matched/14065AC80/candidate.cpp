// 0x000000014065AC80  lane 2r-djd1
// Stops the worker thread: raises the stop flag, signals its event, waits for the thread to end and closes both
// handles.
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

extern void* g_0000000141EF6938;   // 0x0000000141EF6938
extern char volatile g_0000000141EF6940;   // 0x0000000141EF6940
extern void* g_0000000141EF6948;   // 0x0000000141EF6948

// 0x000000014065AC80
void sub_000000014065AC80()
{
    if (g_0000000141EF6948)
    {
        _InterlockedExchange8(&g_0000000141EF6940, 1);
        SetEvent(g_0000000141EF6938);
        WaitForSingleObject(g_0000000141EF6948, 0xFFFFFFFF);
        CloseHandle(g_0000000141EF6948);
        g_0000000141EF6948 = nullptr;
        CloseHandle(g_0000000141EF6938);
    }
}
