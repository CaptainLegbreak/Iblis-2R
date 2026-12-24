#include <string.h>
#include <intrin.h>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);
// The unnamed import slot next to the file functions, read from its arguments: a handle, a class, a buffer and its size.
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandleEx(void* hFile, int nClass, void* pInfo, unsigned int nSize);   // 0x000000014154E518
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, void* pOverlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x000000014154EAA8

struct SystemError_140B4C340 { unsigned int nCode; };
SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340
extern const int g_000000014157AB8C;   // 0x000000014157AB8C
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390

// FILE_BASIC_INFO and FILE_STANDARD_INFO
struct FileBasicInfo_140754930
{
    long long nCreationTime;                // 0x00
    long long nLastAccessTime;              // 0x08
    long long nLastWriteTime;               // 0x10
    long long nChangeTime;                  // 0x18
    unsigned int nFileAttributes;           // 0x20
};
struct FileStandardInfo_140754930
{
    long long nAllocationSize;              // 0x00
    long long nEndOfFile;                   // 0x08
    unsigned int nNumberOfLinks;            // 0x10
    unsigned char bDeletePending;           // 0x14
    unsigned char bDirectory;               // 0x15
};

struct FileInfo_140754930
{
    FileBasicInfo_140754930 tBasic;         // 0x00
    FileStandardInfo_140754930 tStandard;   // 0x28
};
inline long long ToNs(const FileBasicInfo_140754930& t) { return (t.nLastWriteTime - 116444736000000000ll) * 100; }
struct Ticks_140754930 { long long n; Ticks_140754930(long long a) : n(a) {} };
inline Ticks_140754930 Since(long long n) { return Ticks_140754930(n - 116444736000000000ll); }
inline long long ToNs2(long long n) { return Since(n).n * 100; }
inline long long ToNs3(long long n) { long long r = n; r += -116444736000000000ll; long long k = r; k *= 100; return k; }

inline unsigned int GetWriteTime(void* hFile, long long* pTime)
{
    FileInfo_140754930 tInfo;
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
    const unsigned int nError = g_000000014157AB8C;
    _ReadWriteBarrier();   // non-original: keeps the subtraction and the multiplication apart
    *pTime = nSince * 100;
    return nError;
}

struct File_140754930
{
    void* hFile;

    File_140754930() : hFile(reinterpret_cast<void*>(-1)) {}
    ~File_140754930()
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
        const unsigned int nError = sub_0000000140B4C340(&hOpened, szPath, nMode, nFlags).nCode;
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
        return g_000000014157AB8C;
    }
};
struct SharedLock_140754930
{
    _RTL_SRWLOCK* pLock;

    SharedLock_140754930(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockShared(pLock); }
    ~SharedLock_140754930() { ReleaseSRWLockShared(pLock); }
};

struct Settings_140754930
{
    char unk0x00[0x38];
    const char* szDirectory;                // 0x38
};
struct Entry_140754930
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Array_1400E8220 tData;                  // 0x08
    const char* szName;                     // 0x20
    char unk0x28[0x58 - 0x28];
    int nState;                             // 0x58
    long long nTime;                        // 0x60
};

// Loads the entry's file from the directory into memory and notes its write time; 6 when it cannot be opened.
// 0x0000000140754930
int sub_0000000140754930(Entry_140754930* pEntry, Settings_140754930* pSettings)
{
    char szPath[780];
    sub_0000000140B4CA00(szPath, sizeof(szPath), pSettings->szDirectory, pEntry->szName);
    SharedLock_140754930 tLock(&pEntry->tLock);
    File_140754930 tFile;
    if (tFile.Open(szPath, 2, 0) == 0)
    {
        const unsigned long long nSize = tFile.GetSize();
        long long nTime;
        if (GetWriteTime(tFile.hFile, &nTime) == 0)
            pEntry->nTime = nTime;
        sub_0000000140121390(&pEntry->tData, nSize);
        tFile.Read(pEntry->tData.pData, nSize);
        tFile.Close();
        pEntry->nState = 3;
        return 0;
    }
    return 6;
}
