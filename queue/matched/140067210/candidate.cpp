extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause)

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread);
extern "C" unsigned long long __cdecl _beginthreadex(void* pSecurity, unsigned int nStackSize,
    unsigned int (__stdcall* pfnStart)(void*), void* pArgList, unsigned int nInitFlag, unsigned int* pThreadId);
extern "C" int* __cdecl _errno();

unsigned int __stdcall sub_0000000140BC71E0(void* pArg);   // 0x0000000140BC71E0
// iblis: differs passed to _beginthreadex as the thread start routine, so it takes the start-routine signature here
extern const char g_00000001407C46B0[];   // 0x00000001407C46B0

extern void* g_0000000141EFA860;   // 0x0000000141EFA860
extern const void* volatile g_0000000141EFA868;   // 0x0000000141EFA868
extern void* g_0000000141EFA870;   // 0x0000000141EFA870

// (Re)starts the worker thread: waits for and closes the previous one, creates the new one suspended, waits until
// the hand-off slot is free, fills it and resumes the thread. Returns true either way.
// 0x0000000140067210
bool sub_0000000140067210()
{
    if (g_0000000141EFA860)
    {
        WaitForSingleObject(g_0000000141EFA860, 0xFFFFFFFF);
        CloseHandle(g_0000000141EFA860);
        g_0000000141EFA860 = 0;
    }
    unsigned long long hThread = _beginthreadex(0, 0, sub_0000000140BC71E0, &g_0000000141EFA860, 4, 0);
    if (!hThread)
    {
        _errno();
        return true;
    }
    g_0000000141EFA860 = (void*)hThread;
    while (g_0000000141EFA868)
        _mm_pause();
    g_0000000141EFA868 = g_00000001407C46B0;
    g_0000000141EFA870 = 0;
    ResumeThread(g_0000000141EFA860);
    return true;
}
