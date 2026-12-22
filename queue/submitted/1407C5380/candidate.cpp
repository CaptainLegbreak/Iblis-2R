#include <string.h>
#include <intrin.h>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);
// The unnamed import slot next to the file functions, read from its arguments: a handle, a class, a buffer and its size.
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandleEx(void* hFile, int nClass, void* pInfo, unsigned int nSize);   // 0x00000001415DC520
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, void* pOverlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x00000001415DCAC0

struct SystemError_140BC66E0 { unsigned int nCode; };
SystemError_140BC66E0 sub_0000000140BC66E0(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140BC66E0
extern const int g_000000014165C98C;   // 0x000000014165C98C
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
struct Array_1401048D0
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014014C620(Array_1401048D0* pArray, unsigned long long nSize);   // 0x000000014014C620

// FILE_BASIC_INFO and FILE_STANDARD_INFO
struct FileBasicInfo_1407C5380
{
    long long nCreationTime;                // 0x00
    long long nLastAccessTime;              // 0x08
    long long nLastWriteTime;               // 0x10
    long long nChangeTime;                  // 0x18
    unsigned int nFileAttributes;           // 0x20
};
struct FileStandardInfo_1407C5380
{
    long long nAllocationSize;              // 0x00
    long long nEndOfFile;                   // 0x08
    unsigned int nNumberOfLinks;            // 0x10
    unsigned char bDeletePending;           // 0x14
    unsigned char bDirectory;               // 0x15
};

struct FileInfo_1407C5380
{
    FileBasicInfo_1407C5380 tBasic;         // 0x00
    FileStandardInfo_1407C5380 tStandard;   // 0x28
};
inline long long ToNs(const FileBasicInfo_1407C5380& t) { return (t.nLastWriteTime - 116444736000000000ll) * 100; }
struct Ticks_1407C5380 { long long n; Ticks_1407C5380(long long a) : n(a) {} };
inline Ticks_1407C5380 Since(long long n) { return Ticks_1407C5380(n - 116444736000000000ll); }
inline long long ToNs2(long long n) { return Since(n).n * 100; }
inline long long ToNs3(long long n) { long long r = n; r += -116444736000000000ll; long long k = r; k *= 100; return k; }

inline unsigned int GetWriteTime(void* hFile, long long* pTime)
{
    FileInfo_1407C5380 tInfo;
    memset(&tInfo.tBasic, 0, sizeof(tInfo.tBasic));
    if (!GetFileInformationByHandleEx(hFile, 0, &tInfo.tBasic, sizeof(tInfo.tBasic)))
    {
        const unsigned int nFailure = GetLastError();
        // non-original: the time is left unset here; the original reads this place on the stack for it
        *pTime = *reinterpret_cast<const long long*>(&tInfo.tBasic.nFileAttributes);
        return nFailure;
    }
    memset(&tInfo.tStandard, 0, sizeof(tInfo.tStandard));
    if (!GetFileInformationByHandleEx(hFile, 1, &tInfo.tStandard, sizeof(tInfo.tStandard)))
    {
        const unsigned int nFailure = GetLastError();
        // non-original: the time is left unset here; the original reads this place on the stack for it
        *pTime = *reinterpret_cast<const long long*>(&tInfo.tBasic.nFileAttributes);
        return nFailure;
    }
    long long nSince = tInfo.tBasic.nLastWriteTime - 116444736000000000ll;
    const unsigned int nError = g_000000014165C98C;
    _ReadWriteBarrier();   // non-original: keeps the subtraction and the multiplication apart
    *pTime = nSince * 100;
    return nError;
}

struct File_1407C5380
{
    void* hFile;

    File_1407C5380() : hFile(reinterpret_cast<void*>(-1)) {}
    ~File_1407C5380()
    {
        void* const& h = hFile;
        if (h != reinterpret_cast<void*>(-1))
            CloseHandle(h);
    }
    void Close()
    {
        if (hFile != reinterpret_cast<void*>(-1))
        {
            CloseHandle(hFile);
            hFile = reinterpret_cast<void*>(-1);
        }
    }
    unsigned int Open(const char* szPath, unsigned int nMode, unsigned int nFlags)
    {
        void* hOpened = reinterpret_cast<void*>(-1);
        const unsigned int nError = sub_0000000140BC66E0(&hOpened, szPath, nMode, nFlags).nCode;
        hFile = hOpened;
        return nError;
    }
    unsigned long long GetSize() const
    {
        struct { unsigned long long nUnused; long long n; } tSize;   // non-original: puts the size in the original's place on the stack
        if (!GetFileSizeEx(hFile, &tSize.n))
            return 0;
        return tSize.n;
    }
    unsigned int Read(void* pBuffer, unsigned long long nSize)
    {
        unsigned int nRead;
        if (!ReadFile(hFile, pBuffer, (unsigned int)nSize, &nRead, nullptr))
            return GetLastError();
        return g_000000014165C98C;
    }
};
struct SharedLock_1407C5380
{
    _RTL_SRWLOCK* pLock;

    SharedLock_1407C5380(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockShared(pLock); }
    ~SharedLock_1407C5380() { ReleaseSRWLockShared(pLock); }
};

struct Settings_1407C5380
{
    char unk0x00[0x38];
    const char* szDirectory;                // 0x38
};
struct Entry_1407C5380
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Array_1401048D0 tData;                  // 0x08
    const char* szName;                     // 0x20
    char unk0x28[0x58 - 0x28];
    int nState;                             // 0x58
    long long nTime;                        // 0x60
};

// Loads the entry's file from the directory into memory and notes its write time; 6 when it cannot be opened.
// 0x00000001407C5380
int sub_00000001407C5380(Entry_1407C5380* pEntry, Settings_1407C5380* pSettings)
{
    char szPath[780];
    sub_0000000140BC6E70(szPath, sizeof(szPath), pSettings->szDirectory, pEntry->szName);
    SharedLock_1407C5380 tLock(&pEntry->tLock);
    File_1407C5380 tFile;
    if (tFile.Open(szPath, 2, 0) == 0)
    {
        const unsigned long long nSize = tFile.GetSize();
        long long nTime;
        if (GetWriteTime(tFile.hFile, &nTime) == 0)
            pEntry->nTime = nTime;
        sub_000000014014C620(&pEntry->tData, nSize);
        tFile.Read(pEntry->tData.pData, nSize);
        tFile.Close();
        pEntry->nState = 3;
        return 0;
    }
    return 6;
}
