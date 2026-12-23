// Shuts the log files down: when logging is on, waits up to a second for the pending queue to empty,
// then closes each of the 20 log files under the file lock.
#include <stdio.h>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern int g_0000000141EF9B1C;            // 0x0000000141EF9B1C
extern void* g_0000000141E2A1A8;          // 0x0000000141E2A1A8
struct _RTL_SRWLOCK;
extern _RTL_SRWLOCK g_0000000141E2A1B0;   // 0x0000000141E2A1B0
extern char g_0000000141E2A1B8[];         // 0x0000000141E2A1B8
extern FILE* g_0000000141EFBF50[20];      // 0x0000000141EFBF50

// 0x00000001407D04B0
void sub_00000001407D04B0()
{
    if (!g_0000000141EF9B1C)
        return;

    unsigned long nStart = GetTickCount();
    while (GetTickCount() - nStart < 1000)
    {
        AcquireSRWLockExclusive(&g_0000000141E2A1B0);
        if (!g_0000000141E2A1A8)
        {
            ReleaseSRWLockExclusive(&g_0000000141E2A1B0);
            break;
        }
        ReleaseSRWLockExclusive(&g_0000000141E2A1B0);
        Sleep(10);
    }

    for (unsigned long long i = 0; i < 20; ++i)
    {
        AcquireSRWLockExclusive(g_0000000141E2A1B8);
        if (g_0000000141EFBF50[i])
        {
            fclose(g_0000000141EFBF50[i]);
            g_0000000141EFBF50[i] = 0;
        }
        ReleaseSRWLockExclusive(g_0000000141E2A1B8);
    }
}
