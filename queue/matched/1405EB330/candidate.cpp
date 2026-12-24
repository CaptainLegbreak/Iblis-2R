// 0x00000001405EB330  lane 2r-djd1
// Stops the worker thread: raises the stop flag, signals its event, waits for the thread to end and closes both
// handles.
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

extern void* g_0000000141E076D0;   // 0x0000000141E076D0
extern char volatile g_0000000141E076D8;   // 0x0000000141E076D8
extern void* g_0000000141E076E0;   // 0x0000000141E076E0

// 0x00000001405EB330
void sub_00000001405EB330()
{
    if (g_0000000141E076E0)
    {
        _InterlockedExchange8(&g_0000000141E076D8, 1);
        SetEvent(g_0000000141E076D0);
        WaitForSingleObject(g_0000000141E076E0, 0xFFFFFFFF);
        CloseHandle(g_0000000141E076E0);
        g_0000000141E076E0 = nullptr;
        CloseHandle(g_0000000141E076D0);
    }
}
