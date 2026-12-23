// iblis: std:c++17
#include <atomic>
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
typedef int BOOL;
typedef void* HANDLE;
typedef unsigned long DWORD;

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) BOOL __stdcall SetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentProcessId();
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

void ERRORMANAGER_SetMiniDumpThreadName();   // 0x0000000140BE9600

// The request the dump thread reads.
struct DumpRequest_140BE9BB0
{
    HANDLE hFile;                   // 0x00
    void* pExceptionPointers;       // 0x08
    DWORD dwThreadId;               // 0x10
    const char* szComment;          // 0x18
    bool bWritten;                  // 0x20
};

#pragma pack(push, 4)
struct MinidumpExceptionInformation_140BE9A30
{
    DWORD ThreadId;
    void* ExceptionPointers;
    BOOL ClientPointers;
};
struct MinidumpUserStream_140BE9A30
{
    DWORD Type;
    DWORD BufferSize;
    const void* Buffer;
};
struct MinidumpUserStreamInformation_140BE9A30
{
    DWORD UserStreamCount;
    MinidumpUserStream_140BE9A30* UserStreamArray;
};
#pragma pack(pop)

typedef BOOL (*MiniDumpWriteDump_140BE9A30)(HANDLE hProcess, DWORD ProcessId, HANDLE hFile, int DumpType,
    MinidumpExceptionInformation_140BE9A30* ExceptionParam, MinidumpUserStreamInformation_140BE9A30* UserStreamParam, void* CallbackParam);
typedef __int64 (*FARPROC)();
extern FARPROC gpfnMiniDumpWriteDump;   // 0x0000000141F2E960
extern HANDLE g_0000000141D1CAC0;   // 0x0000000141D1CAC0

extern _RTL_CRITICAL_SECTION g_0000000141F3E9B8;   // 0x0000000141F3E9B8
extern HANDLE g_0000000141F2E940;   // 0x0000000141F2E940
extern HANDLE g_0000000141F3E9F0;   // 0x0000000141F3E9F0
extern DumpRequest_140BE9BB0* g_0000000141F2E970;   // 0x0000000141F2E970

// The minidump thread: writes each requested dump (with the request's comment as a user stream) and signals it done.
// 0x0000000140BE9A30
DWORD __stdcall sub_0000000140BE9A30(void* pParam)
{
    std::atomic<int> nUnused(0);
    nUnused.load(std::memory_order_relaxed);
    ERRORMANAGER_SetMiniDumpThreadName();
    for (;;)
    {
        WaitForSingleObject(g_0000000141F2E940, 0xFFFFFFFF);
        DumpRequest_140BE9BB0* pRequest = g_0000000141F2E970;
        if (!pRequest)
            break;
        const DWORD dwThreadId = pRequest->dwThreadId;
        const char* szComment = pRequest->szComment;
        VanishingLoop(1);
        MinidumpExceptionInformation_140BE9A30 tException;
        tException.ThreadId = dwThreadId;
        tException.ExceptionPointers = pRequest->pExceptionPointers;
        tException.ClientPointers = 0;
        VanishingLoop(1);
        MinidumpUserStream_140BE9A30 tStream;
        MinidumpUserStreamInformation_140BE9A30 tStreams;
        DWORD nStreams = 0;
        if (szComment)
        {
            tStream.Type = 0x1000;
            tStream.BufferSize = (DWORD)strlen(szComment) + 1;
            tStream.Buffer = szComment;
            nStreams = 1;
        }
        tStreams.UserStreamCount = nStreams;
        tStreams.UserStreamArray = &tStream;
        EnterCriticalSection(&g_0000000141F3E9B8);
        bool bWritten;
        MiniDumpWriteDump_140BE9A30 pfnWrite = (MiniDumpWriteDump_140BE9A30)gpfnMiniDumpWriteDump;
        if (!pfnWrite)
            bWritten = false;
        else
            bWritten = pfnWrite(g_0000000141D1CAC0, GetCurrentProcessId(), pRequest->hFile, 0x40,
                                pRequest->pExceptionPointers ? &tException : nullptr, &tStreams, nullptr) != 0;
        pRequest->bWritten = bWritten;
        LeaveCriticalSection(&g_0000000141F3E9B8);
        SetEvent(g_0000000141F3E9F0);
    }
    return 0;
}
