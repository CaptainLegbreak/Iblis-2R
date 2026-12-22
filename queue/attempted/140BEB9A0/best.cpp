#include <string.h>
typedef unsigned long DWORD;
typedef void* HANDLE;
typedef int BOOL;

struct THREADENTRY32
{
    DWORD dwSize;                           // 0x00
    DWORD cntUsage;                         // 0x04
    DWORD th32ThreadID;                     // 0x08
    DWORD th32OwnerProcessID;               // 0x0C
    long tpBasePri;                         // 0x10
    long tpDeltaPri;                        // 0x14
    DWORD dwFlags;                          // 0x18
};

extern "C" __declspec(dllimport) HANDLE CreateToolhelp32Snapshot(DWORD dwFlags, DWORD th32ProcessID);
extern "C" __declspec(dllimport) DWORD GetCurrentProcessId();
extern "C" __declspec(dllimport) BOOL Thread32First(HANDLE hSnapshot, THREADENTRY32* lpte);
extern "C" __declspec(dllimport) BOOL Thread32Next(HANDLE hSnapshot, THREADENTRY32* lpte);
extern "C" __declspec(dllimport) BOOL CloseHandle(HANDLE hObject);

typedef void (*WriteFn_140BEB9A0)(void* pContext, const char* szText);
void sub_0000000140BEAAF0(DWORD nThreadId, void* pThreadContext, WriteFn_140BEB9A0 pfnWrite, void* pContext, bool b5, bool b6, int n7, void* p8);   // 0x0000000140BEAAF0

// Writes the call stack of every thread of this process but one, each followed by an empty line.
// 0x0000000140BEB9A0
void sub_0000000140BEB9A0(WriteFn_140BEB9A0 pfnWrite, void* pContext, DWORD nSkippedThreadId)
{
    THREADENTRY32 tEntry;
    memset(&tEntry, 0, sizeof(tEntry));
    tEntry.dwSize = sizeof(tEntry);
    HANDLE hSnapshot = CreateToolhelp32Snapshot(4, 0);
    if (hSnapshot == (HANDLE)-1)
        return;
    DWORD nProcessId = GetCurrentProcessId();
    if (Thread32First(hSnapshot, &tEntry))
    {
        do
        {
            if (tEntry.th32OwnerProcessID == nProcessId && tEntry.th32ThreadID != nSkippedThreadId)
            {
                sub_0000000140BEAAF0(tEntry.th32ThreadID, nullptr, pfnWrite, pContext, true, true, 0, 0);
                pfnWrite(pContext, "\n");
            }
        } while (Thread32Next(hSnapshot, &tEntry));
    }
    CloseHandle(hSnapshot);
}
