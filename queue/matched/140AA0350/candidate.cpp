// iblis: std:c++17
// iblis: eh:s
#include <new>
#include <malloc.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* lpFileName, unsigned long dwDesiredAccess, unsigned long dwShareMode, void* lpSecurityAttributes, unsigned long dwCreationDisposition, unsigned long dwFlagsAndAttributes, void* hTemplateFile);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall CreateIoCompletionPort(void* FileHandle, void* ExistingCompletionPort, unsigned long long CompletionKey, unsigned long NumberOfConcurrentThreads);

void sub_0000000140AFC000(unsigned int nError, const char* szWhat);   // 0x0000000140AFC000

struct Worker_140AFAF20
{
    void* pOwner;                   // 0x00
    bool bBuffered;                 // 0x08
    void* hPort;                    // 0x10
};

// Maps a platform result code to the store's own result value (0x0000000140AFABE0, inlined).
inline unsigned char MapResult_140AFABE0(unsigned int nResult)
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
        sub_0000000140AFC000(nResult, "Encountered an unexpected result.");
        return 7;
    }
}

// Opens a file for overlapped I/O on the worker's completion port. The mode picks the access and what happens when
// the file exists or doesn't; returns 1 for an unknown mode.
// 0x0000000140AFB040
static __declspec(noinline) unsigned char sub_0000000140AFB040(Worker_140AFAF20* pWorker, void** phFile, const char* szPath, unsigned char nMode)
{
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
            sub_0000000140AFC000(nError, "Failed to open file.");
        return MapResult_140AFABE0(nError);
    }
    CreateIoCompletionPort(*phFile, pWorker->hPort, 1, 0);
    return 0;
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Object;
struct Object_0000000140045730;

struct StringView_140AA0350
{
    const char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
};

struct Handle_140AA0350
{
    void* hFile;

    __forceinline Handle_140AA0350() : hFile((void*)-1) {}
    __forceinline Handle_140AA0350(Handle_140AA0350&& tOther) : hFile(tOther.Release()) {}
    __forceinline void* Release()
    {
        void* hResult = hFile;
        hFile = (void*)-1;
        return hResult;
    }
    // 0x0000000140AFAC40
    ~Handle_140AA0350() noexcept(false)
    {
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
    }
};

extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88
extern Object_0000000140045730 g_0000000141D643B0;   // 0x0000000141D643B0
extern sub_0000000140B4D810_Object g_0000000141D64438;   // 0x0000000141D64438
extern _RTL_SRWLOCK g_0000000141D644D0;   // 0x0000000141D644D0

void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

struct Archive_140AAF7D0
{
    char aData[0x148];
    Archive_140AAF7D0(Handle_140AA0350 tFile, StringView_140AA0350 tName, Object_0000000140045730* pOwner);   // 0x0000000140AAF7D0
};

// Opens a file by name and makes an archive object over it, or returns null. The open function's body is in the unit
// because link-time code generation knew that it doesn't keep the handle's address.
// 0x0000000140AA0350
Archive_140AAF7D0* sub_0000000140AA0350(const StringView_140AA0350* pName)
{
    unsigned long long nSize = pName->nSize;
    if (nSize != 0)
    {
        const char* szName = pName->pData;
        Handle_140AA0350 tFile;
        if (sub_0000000140AFB040(static_cast<Worker_140AFAF20*>(g_0000000141CFBE88), &tFile.hFile, szName, 2) != 0)
            goto failed;
        AcquireSRWLockExclusive(&g_0000000141D644D0);
        void* pMemory = sub_0000000140B4DC60(&g_0000000141D64438);
        ReleaseSRWLockExclusive(&g_0000000141D644D0);
        StringView_140AA0350 tName;
        tName.pData = szName;
        tName.nSize = nSize;
        return new (pMemory) Archive_140AAF7D0(static_cast<Handle_140AA0350&&>(tFile), tName, &g_0000000141D643B0);
    }
failed:
    return nullptr;
}
