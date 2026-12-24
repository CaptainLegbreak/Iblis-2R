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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Array_1400E8220() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Array_1400E8220()
    {
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pData);
    }
};
void sub_00000001400E8580(Array_1400E8220* pArray, const char* pFirst, const char* pLast);   // 0x00000001400E8580

struct Array_1404AA120;
void sub_00000001404AA120(Array_1404AA120* pThis, Array_1404AA120* pOther);   // 0x00000001404AA120

int sub_000000014016A0F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014016A0F0
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00

struct SystemError_140B4C340
{
    unsigned int nCode;
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340

// A file handle, closed with it.
struct File_1409EC6F0
{
    void* hFile = (void*)-1;

    ~File_1409EC6F0()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
};

struct Lock_1409EC6F0
{
    PSRWLOCK p;
    Lock_1409EC6F0(PSRWLOCK pLock) : p(pLock) { AcquireSRWLockExclusive(p); }
    ~Lock_1409EC6F0() { ReleaseSRWLockExclusive(p); }
};

struct ShaderDebugInfoIdentifier_1409EC6F0
{
    unsigned long long id[2];
};

struct Aftermath_1409EC6F0
{
    char pad000[0x98];
    int (*GetShaderDebugInfoIdentifier)(int nVersion, const void* pInfo, unsigned int nSize, ShaderDebugInfoIdentifier_1409EC6F0* pId);   // 0x98
    char pad0A0[0xC0 - 0xA0];
    const char* szDumpFolder;               // 0xC0
};

struct InfoMap_1409ED590;
Array_1404AA120* sub_00000001409ED590(InfoMap_1409ED590* pMap, const ShaderDebugInfoIdentifier_1409EC6F0* pId);   // 0x00000001409ED590

struct Tracker_1409EC6F0
{
    char pad00[0x40];
    Aftermath_1409EC6F0* pAftermath;        // 0x40
    SRWLOCK tLock;                          // 0x48
    char tInfos[8];                         // 0x50
};

// 0x00000001409EC6F0
void sub_00000001409EC6F0(const void* pInfo, unsigned int nSize, Tracker_1409EC6F0* pTracker)
{
    Lock_1409EC6F0 tLock(&pTracker->tLock);
    ShaderDebugInfoIdentifier_1409EC6F0 tId = {};
    pTracker->pAftermath->GetShaderDebugInfoIdentifier(0x209, pInfo, nSize, &tId);
    Array_1400E8220 tCopy;
    sub_00000001400E8580(&tCopy, (const char*)pInfo, (const char*)pInfo + nSize);
    sub_00000001404AA120(sub_00000001409ED590((InfoMap_1409ED590*)pTracker->tInfos, &tId), (Array_1404AA120*)&tCopy);
    char szName[256];
    sub_000000014016A0F0(szName, "shader-%p-%p.nvdbg", tId.id[0], tId.id[1]);
    char szPath[0x30C];
    sub_0000000140B4CA00(szPath, sizeof(szPath), pTracker->pAftermath->szDumpFolder, szName);
    File_1409EC6F0 tFile;
    unsigned long nWritten;
    if (!sub_0000000140B4C340(&tFile.hFile, szPath, 4, 0).nCode)
    {
        if (!WriteFile(tFile.hFile, pInfo, nSize, &nWritten, nullptr))
            GetLastError();
    }
}
