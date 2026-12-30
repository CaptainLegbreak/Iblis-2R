// Shuts the module's threads down, giving each five seconds to end before it is killed, and forgets the two callbacks.
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall TerminateThread(void* hThread, unsigned long dwExitCode);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
void sub_00000001414B11C0();   // 0x00000001414B11C0
void sub_00000001414B74F0();   // 0x00000001414B74F0
extern bool g_0000000141C64C30;     // 0x0000000141C64C30
extern bool g_0000000141C64C33;     // 0x0000000141C64C33
extern bool g_0000000141C64C34;     // 0x0000000141C64C34
extern bool g_0000000141C64C35;     // 0x0000000141C64C35
extern void* g_0000000141C75C00[8]; // 0x0000000141C75C00
extern void* g_0000000141C75CA0;    // 0x0000000141C75CA0
// iblis: differs a thread handle; the other source only passes the number on
extern void* g_0000000141C75CA8;    // 0x0000000141C75CA8
// iblis: differs a thread handle; the other source only passes the number on
extern void* g_0000000141C75CB0;    // 0x0000000141C75CB0
typedef void (*PFNFree_1414B23B0)(void* p);
typedef void (*PFN1414B6A70)();
extern PFNFree_1414B23B0 g_0000000141C761F0;    // 0x0000000141C761F0
extern PFN1414B6A70 g_0000000141C761F8;    // 0x0000000141C761F8

static inline void EndThread(void*& hThread)
{
    if (hThread)
    {
        if (WaitForSingleObject(hThread, 5000) == 0x102)
            TerminateThread(hThread, 0);
        hThread = nullptr;
    }
}

// 0x00000001414B2B70
bool sub_00000001414B2B70()
{
    if (g_0000000141C64C30 == true)
    {
        sub_00000001414B11C0();
        g_0000000141C64C34 = false;
        EndThread(g_0000000141C75CA0);
        g_0000000141C64C33 = false;
        for (int i = 0; i < 8; ++i)
            EndThread(g_0000000141C75C00[i]);
        g_0000000141C64C35 = false;
        ReleaseSemaphore(g_0000000141C75CB0, 1, nullptr);
        EndThread(g_0000000141C75CA8);
        sub_00000001414B74F0();
        g_0000000141C64C30 = false;
    }
    g_0000000141C761F8 = nullptr;
    g_0000000141C761F0 = nullptr;
    return true;
}
