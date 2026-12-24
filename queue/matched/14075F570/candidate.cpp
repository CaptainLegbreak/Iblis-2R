// Shuts the log files down: when logging is on, waits up to a second for the pending queue to empty,
// then closes each of the 20 log files under the file lock.
#include <stdio.h>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern int g_0000000141E0A8AC;            // 0x0000000141E0A8AC
extern void* g_0000000141D3AEF8;          // 0x0000000141D3AEF8
struct _RTL_SRWLOCK;
extern _RTL_SRWLOCK g_0000000141D3AF00;   // 0x0000000141D3AF00
extern char g_0000000141D3AF08[];         // 0x0000000141D3AF08
extern FILE* g_0000000141E0CCE0[20];      // 0x0000000141E0CCE0

// 0x000000014075F570
void sub_000000014075F570()
{
    if (!g_0000000141E0A8AC)
        return;

    unsigned long nStart = GetTickCount();
    while (GetTickCount() - nStart < 1000)
    {
        AcquireSRWLockExclusive(&g_0000000141D3AF00);
        if (!g_0000000141D3AEF8)
        {
            ReleaseSRWLockExclusive(&g_0000000141D3AF00);
            break;
        }
        ReleaseSRWLockExclusive(&g_0000000141D3AF00);
        Sleep(10);
    }

    for (unsigned long long i = 0; i < 20; ++i)
    {
        AcquireSRWLockExclusive(g_0000000141D3AF08);
        if (g_0000000141E0CCE0[i])
        {
            fclose(g_0000000141E0CCE0[i]);
            g_0000000141E0CCE0[i] = 0;
        }
        ReleaseSRWLockExclusive(g_0000000141D3AF08);
    }
}
