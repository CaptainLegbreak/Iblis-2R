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

    StringView_140AA0350() = default;
    __forceinline StringView_140AA0350(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    __forceinline StringView_140AA0350 Get() const { StringView_140AA0350 t; t.pData = pData; t.nSize = nSize; return t; }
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
    ~Handle_140AA0350()
    {
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
    }
};

extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A path with a 155-byte buffer of its own; the top bit of the capacity marks that buffer.
struct PathText_140AA9580
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x9B];                 // 0x18

    __forceinline PathText_140AA9580(const StringView_140AA0350& tText)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        const unsigned long long nLength = tText.nSize;
        const char* pText = tText.pData;
        nCapacity = 0x800000000000009A;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength != 0)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~PathText_140AA9580() noexcept(false)
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Archive_140AAF7D0
{
    char aData[0x148];
    Archive_140AAF7D0(Handle_140AA0350 tFile, StringView_140AA0350 tName, void* pOwner);   // 0x0000000140AAF7D0
};

struct Folder_140AA9580
{
    void* p00;                          // 0x00
    StringView_140AA0350 tRoot;         // 0x08
    char aUnk18[0x70];                  // 0x18
    char aPool[0x98];                   // 0x88
    _RTL_SRWLOCK tLock;                 // 0x120
};

// Opens a file under the folder's root path and makes an archive object over it, or returns null. The open function's
// body is in the unit because link-time code generation knew that it doesn't keep the handle's address.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x0000000140AA9580
Archive_140AAF7D0* sub_0000000140AA9580(Folder_140AA9580* pFolder, const StringView_140AA0350* pName)
{
    ParamHold<const StringView_140AA0350*> t_pName(pName);
    PathText_140AA9580 tPath(pFolder->tRoot);
    ((String_1400357E0*)&tPath)->append(t_pName.v->pData, t_pName.v->nSize);
    Handle_140AA0350 tFile;
    if (sub_0000000140AFB040(static_cast<Worker_140AFAF20*>(g_0000000141CFBE88), &tFile.hFile, tPath.pData, 2) != 0)
        return nullptr;
    AcquireSRWLockExclusive(&pFolder->tLock);
    void* pMemory = sub_0000000140B4DC60((sub_0000000140B4D810_Object*)pFolder->aPool);
    ReleaseSRWLockExclusive(&pFolder->tLock);
    return new (pMemory) Archive_140AAF7D0(static_cast<Handle_140AA0350&&>(tFile), t_pName.v->Get(), pFolder);
}
