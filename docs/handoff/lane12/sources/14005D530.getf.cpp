#include <atomic>

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytes, unsigned int* pWritten, void* pOverlapped);
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* hFile);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An operating-system error code.
struct SystemError_140B51060
{
    unsigned int nCode;
};
extern const SystemError_140B51060 g_000000014165C98C;   // 0x000000014165C98C

struct File_14005D530
{
    void* hFile;                            // 0x00

    bool IsOpen() const { return hFile != (void*)-1; }
    SystemError_140B51060 Write(const void* pData, unsigned int nSize)
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
            return { GetLastError() };
        return g_000000014165C98C;
    }
    SystemError_140B51060 Flush()
    {
        if (!FlushFileBuffers(hFile))
            return { GetLastError() };
        return g_000000014165C98C;
    }
};
unsigned int sub_0000000140BC66E0(File_14005D530* pFile, const char* szName, unsigned int nAccess, unsigned int nShare);   // 0x0000000140BC66E0

struct Lock_14005D530
{
    void* p;                                // 0x00

    void Lock() { AcquireSRWLockExclusive((_RTL_SRWLOCK*)this); }
    void Unlock() { ReleaseSRWLockExclusive((_RTL_SRWLOCK*)this); }
};
struct Guard_14005D530
{
    Lock_14005D530& tLock;

    Guard_14005D530(Lock_14005D530& t) : tLock(t) { tLock.Lock(); }
    ~Guard_14005D530() { tLock.Unlock(); }
};

struct String_14005D530
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~String_14005D530()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Link_14005D530
{
    Link_14005D530* pPrev;                  // 0x00
    Link_14005D530* pNext;                  // 0x08
};
struct Line_14005D530 : Link_14005D530
{
    String_14005D530 sText;                 // 0x10
};
template <class T> inline void Exchange(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}
// A list of lines, linked both ways and closed through the list itself.
struct Lines_14005D530
{
    Link_14005D530 tEnds;                   // 0x00
    unsigned long long nCount;              // 0x10

    Lines_14005D530()
    {
        tEnds.pPrev = &tEnds;
        tEnds.pNext = &tEnds;
        nCount = 0;
    }
    ~Lines_14005D530() { Clear(); }

    void Relink()
    {
        if (!nCount)
        {
            tEnds.pNext = &tEnds;
            tEnds.pPrev = &tEnds;
        }
        else
        {
            tEnds.pNext->pPrev = &tEnds;
            tEnds.pPrev->pNext = &tEnds;
        }
    }
    void Swap(Lines_14005D530& tOther)
    {
        Exchange(tEnds, tOther.tEnds);
        Exchange(nCount, tOther.nCount);
        Relink();
        tOther.Relink();
    }
    void Clear()
    {
        Link_14005D530* p = tEnds.pNext;
        tEnds.pNext = &tEnds;
        tEnds.pPrev = &tEnds;
        nCount = 0;
        while (p != &tEnds)
        {
            Link_14005D530* const pNext = p->pNext;
            ((Line_14005D530*)p)->~Line_14005D530();
            sub_0000000140BB4BD0()->Free(p);
            p = pNext;
        }
    }
};

struct LogFile_14005D530
{
    const char* szName;                     // 0x000
    char aUnknown008[0x320];
    Lines_14005D530 tQueue;                 // 0x328
    Lock_14005D530 tQueueLock;              // 0x340
    Lock_14005D530 tFileLock;               // 0x348
    File_14005D530 tFile;                   // 0x350
    std::atomic<bool> bPending;             // 0x358

    File_14005D530* GetFile()
    {
        if (!tFile.IsOpen())
        {
            if (sub_0000000140BC66E0(&tFile, szName, 6, 0))
                return nullptr;
        }
        return &tFile;
    }
    bool Flush();
};

// Writes the queued lines to the log file, which it opens on first use.
// 0x000000014005D530
bool LogFile_14005D530::Flush()
{
    Guard_14005D530 tFileGuard(tFileLock);
    File_14005D530* const pFile = GetFile();
    if (!pFile)
        return false;
    Lines_14005D530 tLines;
    {
        Guard_14005D530 tQueueGuard(tQueueLock);
        tLines.Swap(tQueue);
        bPending = false;
    }
    for (Link_14005D530* p = tLines.tEnds.pNext; p != &tLines.tEnds; p = p->pNext)
    {
        Line_14005D530* const pLine = (Line_14005D530*)p;
        if (pFile->Write(pLine->sText.pData, (unsigned int)pLine->sText.nSize).nCode)
            return false;
    }
    pFile->Flush();
    return true;
}
