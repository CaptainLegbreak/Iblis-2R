extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause)

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread);
extern "C" unsigned long long __cdecl _beginthreadex(void* pSecurity, unsigned int nStackSize,
    unsigned int (__stdcall* pfnStart)(void*), void* pArgList, unsigned int nInitFlag, unsigned int* pThreadId);
extern "C" int* __cdecl _errno();

unsigned int __stdcall sub_0000000140B4CD70(void* pArg);   // 0x0000000140B4CD70
// iblis: differs passed to _beginthreadex as the thread start routine, so it takes the start-routine signature here
extern const char g_0000000140753AE0[];   // 0x0000000140753AE0

extern void* g_0000000141E0B5F0;   // 0x0000000141E0B5F0
extern const void* volatile g_0000000141E0B5F8;   // 0x0000000141E0B5F8
extern void* g_0000000141E0B600;   // 0x0000000141E0B600

// (Re)starts the worker thread: waits for and closes the previous one, creates the new one suspended, waits until
// the hand-off slot is free, fills it and resumes the thread. Returns true either way.
// 0x0000000140062020
bool sub_0000000140062020()
{
    if (g_0000000141E0B5F0)
    {
        WaitForSingleObject(g_0000000141E0B5F0, 0xFFFFFFFF);
        CloseHandle(g_0000000141E0B5F0);
        g_0000000141E0B5F0 = 0;
    }
    unsigned long long hThread = _beginthreadex(0, 0, sub_0000000140B4CD70, &g_0000000141E0B5F0, 4, 0);
    if (!hThread)
    {
        _errno();
        return true;
    }
    g_0000000141E0B5F0 = (void*)hThread;
    while (g_0000000141E0B5F8)
        _mm_pause();
    g_0000000141E0B5F8 = g_0000000140753AE0;
    g_0000000141E0B600 = 0;
    ResumeThread(g_0000000141E0B5F0);
    return true;
}
