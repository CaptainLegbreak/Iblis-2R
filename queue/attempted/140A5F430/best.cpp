// The GPU crash tracker's shader debug info callback: under the tracker's lock, takes the info's identifier, keeps a
// copy of the info under that identifier and writes the info to shader-<id>-<id>.nvdbg in the dump folder.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK, *PSRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(PSRWLOCK SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(PSRWLOCK SRWLock);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned long nToWrite, unsigned long* pnWritten, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1401048D0
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Array_1401048D0() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Array_1401048D0()
    {
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pData);
    }
};
void sub_0000000140104C30(Array_1401048D0* pArray, const char* pFirst, const char* pLast);   // 0x0000000140104C30

struct Array_1405183D0;
void sub_00000001405183D0(Array_1405183D0* pThis, Array_1405183D0* pOther);   // 0x00000001405183D0

int sub_00000001401A79E0(char* szBuffer, const char* szFormat, ...);   // 0x00000001401A79E0
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70

struct SystemError_140BC66E0
{
    unsigned int nCode;
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) SystemError_140BC66E0 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140BC66E0

// A file handle, closed with it.
struct File_140A5F430
{
    void* hFile = (void*)-1;

    ~File_140A5F430()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
};

struct Lock_140A5F430
{
    PSRWLOCK p;
    Lock_140A5F430(PSRWLOCK pLock) : p(pLock) { AcquireSRWLockExclusive(p); }
    ~Lock_140A5F430() { ReleaseSRWLockExclusive(p); }
};

struct ShaderDebugInfoIdentifier_140A5F430
{
    unsigned long long id[2];
};

struct Aftermath_140A5F430
{
    char pad000[0x98];
    int (*GetShaderDebugInfoIdentifier)(int nVersion, const void* pInfo, unsigned int nSize, ShaderDebugInfoIdentifier_140A5F430* pId);   // 0x98
    char pad0A0[0xC0 - 0xA0];
    const char* szDumpFolder;               // 0xC0
};

struct InfoMap_140A602D0;
Array_1405183D0* sub_0000000140A602D0(InfoMap_140A602D0* pMap, const ShaderDebugInfoIdentifier_140A5F430* pId);   // 0x0000000140A602D0

struct Tracker_140A5F430
{
    char pad00[0x40];
    Aftermath_140A5F430* pAftermath;        // 0x40
    SRWLOCK tLock;                          // 0x48
    char tInfos[8];                         // 0x50
};

// 0x0000000140A5F430
void sub_0000000140A5F430(const void* pInfo, unsigned int nSize, Tracker_140A5F430* pTracker)
{
    Lock_140A5F430 tLock(&pTracker->tLock);
    ShaderDebugInfoIdentifier_140A5F430 tId = {};
    pTracker->pAftermath->GetShaderDebugInfoIdentifier(0x209, pInfo, nSize, &tId);
    Array_1401048D0 tCopy;
    sub_0000000140104C30(&tCopy, (const char*)pInfo, (const char*)pInfo + nSize);
    sub_00000001405183D0(sub_0000000140A602D0((InfoMap_140A602D0*)pTracker->tInfos, &tId), (Array_1405183D0*)&tCopy);
    char szName[256];
    sub_00000001401A79E0(szName, "shader-%p-%p.nvdbg", tId.id[0], tId.id[1]);
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), pTracker->pAftermath->szDumpFolder, szName);
    File_140A5F430 tFile;
    unsigned long nWritten;
    if (!sub_0000000140BC66E0(&tFile.hFile, szPath, 4, 0).nCode)
    {
        if (!WriteFile(tFile.hFile, pInfo, nSize, &nWritten, nullptr))
            GetLastError();
    }
}
