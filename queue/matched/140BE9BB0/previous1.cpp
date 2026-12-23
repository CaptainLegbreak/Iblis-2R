// Writes a minidump to a UTF-8 path: loads DbgHelp if needed, creates the file and hands the request to the dump
// thread (its event at 0x141F2E940), waiting for it to finish. Returns whether the dump was written.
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
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, DWORD dwFlags, const char* lpMultiByteStr,
                                                                   int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(const wchar_t* lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
                                                              void* lpSecurityAttributes, DWORD dwCreationDisposition,
                                                              DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) BOOL __stdcall SetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

typedef struct HINSTANCE__* HMODULE;
extern HMODULE ghDbgHelp;   // 0x0000000141F2E908
bool ERRORMANAGER_LoadDbgHelp();   // 0x0000000140BE9650
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40

// The request the dump thread reads.
struct DumpRequest_140BE9BB0
{
    HANDLE hFile;                   // 0x00
    void* pExceptionPointers;       // 0x08
    DWORD dwThreadId;               // 0x10
    const char* szComment;          // 0x18
    bool bWritten;                  // 0x20
};

extern bool g_0000000141F2E905;   // 0x0000000141F2E905
extern _RTL_CRITICAL_SECTION g_0000000141F3E9B8;   // 0x0000000141F3E9B8
extern _RTL_CRITICAL_SECTION g_0000000141F2E978;   // 0x0000000141F2E978
extern HANDLE g_0000000141F2E940;   // 0x0000000141F2E940
extern HANDLE g_0000000141F3E9F0;   // 0x0000000141F3E9F0
extern DumpRequest_140BE9BB0* g_0000000141F2E970;   // 0x0000000141F2E970

// 0x0000000140BE9BB0
bool sub_0000000140BE9BB0(const char* szPath, void* pUnused, void* pExceptionPointers)
{
    if (!g_0000000141F2E905)
        return false;

    EnterCriticalSection(&g_0000000141F3E9B8);
    if (!ghDbgHelp && !ERRORMANAGER_LoadDbgHelp())
    {
        LeaveCriticalSection(&g_0000000141F3E9B8);
        return false;
    }
    LeaveCriticalSection(&g_0000000141F3E9B8);

    wchar_t wszPath[0x104];
    if (MultiByteToWideChar(0xFDE9, 0, szPath, -1, wszPath, 0x104) <= 0)
        return false;

    HANDLE hFile = CreateFileW(wszPath, 0x40000000, 3, nullptr, 2, 0x80, nullptr);
    if (hFile == (HANDLE)-1)
        return false;

    EnterCriticalSection(&g_0000000141F2E978);
    DumpRequest_140BE9BB0 tRequest;
    tRequest.hFile = hFile;
    tRequest.dwThreadId = GetCurrentThreadId();
    tRequest.szComment = g_00000001415F6C40;
    g_0000000141F2E970 = &tRequest;
    tRequest.pExceptionPointers = pExceptionPointers;
    tRequest.bWritten = false;
    SetEvent(g_0000000141F2E940);
    WaitForSingleObject(g_0000000141F3E9F0, 0xFFFFFFFF);
    g_0000000141F2E970 = nullptr;
    LeaveCriticalSection(&g_0000000141F2E978);
    CloseHandle(hFile);
    return tRequest.bWritten;
}
