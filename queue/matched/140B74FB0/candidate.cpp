#include <malloc.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* lpFileName, unsigned long dwDesiredAccess, unsigned long dwShareMode, void* lpSecurityAttributes, unsigned long dwCreationDisposition, unsigned long dwFlagsAndAttributes, void* hTemplateFile);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall CreateIoCompletionPort(void* FileHandle, void* ExistingCompletionPort, unsigned long long CompletionKey, unsigned long NumberOfConcurrentThreads);

void sub_0000000140B75F70(unsigned int nError, const char* szWhat);   // 0x0000000140B75F70

struct Worker_140B74E90
{
    void* pOwner;                   // 0x00
    bool bBuffered;                 // 0x08
    void* hPort;                    // 0x10
};

// Maps a platform result code to the store's own result value (0x0000000140B74B50, inlined).
inline unsigned char MapResult_140B74B50(unsigned int nResult)
{
    switch (nResult)
    {
    case 0:
        return 0;
    case 2:
    case 3:
        return 4;
    case 5:
        return 5;
    case 0x26:
        return 6;
    case 0x3E3:
        return 3;
    default:
        sub_0000000140B75F70(nResult, "Encountered an unexpected result.");
        return 7;
    }
}

// Opens a file for overlapped I/O on the worker's completion port. The mode picks the access and what happens when
// the file exists or doesn't; returns 1 for an unknown mode.
struct Worker_140B3E8B0;

// 0x0000000140B74FB0
unsigned char sub_0000000140B74FB0(Worker_140B3E8B0* pWorkerArg, void** phFile, const char* szPath, unsigned char nMode)
{
    Worker_140B74E90* pWorker = (Worker_140B74E90*)pWorkerArg;
    unsigned long dwAccess;
    unsigned long dwCreation;
    switch (nMode)
    {
    case 0:
        dwAccess = 0x40000000;
        dwCreation = 4;
        break;
    case 1:
        dwAccess = 0xC0000000;
        dwCreation = 4;
        break;
    case 2:
        dwAccess = 0x80000000;
        dwCreation = 3;
        break;
    case 3:
        dwAccess = 0xC0000000;
        dwCreation = 3;
        break;
    case 4:
        dwAccess = 0x40000000;
        dwCreation = 2;
        break;
    case 5:
        dwAccess = 0xC0000000;
        dwCreation = 2;
        break;
    default:
        return 1;
    }
    bool bBuffered = pWorker->bBuffered;
    wchar_t* szWide = (wchar_t*)_alloca((strlen(szPath) + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, szPath, -1, szWide, 0x3FFFFFFF);
    *phFile = CreateFileW(szWide, dwAccess, 7, nullptr, dwCreation, bBuffered ? 0x40000080 : 0x60000080, nullptr);
    if (*phFile == (void*)-1)
    {
        unsigned int nError = GetLastError();
        if (nError != 2)
            sub_0000000140B75F70(nError, "Failed to open file.");
        return MapResult_140B74B50(nError);
    }
    CreateIoCompletionPort(*phFile, pWorker->hPort, 1, 0);
    return 0;
}
