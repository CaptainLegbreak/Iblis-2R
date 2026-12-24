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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An operating-system error code.
struct SystemError_140AD7100
{
    unsigned int nCode;
};
extern const SystemError_140AD7100 g_000000014157AB8C;   // 0x000000014157AB8C

struct File_14005D510
{
    void* hFile;                            // 0x00

    bool IsOpen() const { return hFile != (void*)-1; }
    SystemError_140AD7100 Write(const void* pData, unsigned int nSize)
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
            return { GetLastError() };
        return g_000000014157AB8C;
    }
    SystemError_140AD7100 Flush()
    {
        if (!FlushFileBuffers(hFile))
            return { GetLastError() };
        return g_000000014157AB8C;
    }
};
unsigned int sub_0000000140B4C340(File_14005D510* pFile, const char* szName, unsigned int nAccess, unsigned int nShare);   // 0x0000000140B4C340

struct Lock_14005D510
{
    void* p;                                // 0x00

    void Lock() { AcquireSRWLockExclusive((_RTL_SRWLOCK*)this); }
    void Unlock() { ReleaseSRWLockExclusive((_RTL_SRWLOCK*)this); }
};
struct Guard_14005D510
{
    Lock_14005D510& tLock;

    Guard_14005D510(Lock_14005D510& t) : tLock(t) { tLock.Lock(); }
    ~Guard_14005D510() { tLock.Unlock(); }
};

struct String_14005D510
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~String_14005D510()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Link_14005D510
{
    Link_14005D510* pPrev;                  // 0x00
    Link_14005D510* pNext;                  // 0x08
};
struct Line_14005D510 : Link_14005D510
{
    String_14005D510 sText;                 // 0x10
};
template <class T> inline void Exchange(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}
// A list of lines, linked both ways and closed through the list itself.
struct Lines_14005D510
{
    Link_14005D510 tEnds;                   // 0x00
    unsigned long long nCount;              // 0x10

    Lines_14005D510()
    {
        tEnds.pPrev = &tEnds;
        tEnds.pNext = &tEnds;
        nCount = 0;
    }
    ~Lines_14005D510() { Clear(); }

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
    void Swap(Lines_14005D510& tOther)
    {
        Exchange(tEnds, tOther.tEnds);
        Exchange(nCount, tOther.nCount);
        Relink();
        tOther.Relink();
    }
    void Clear()
    {
        Link_14005D510* p = tEnds.pNext;
        tEnds.pNext = &tEnds;
        tEnds.pPrev = &tEnds;
        nCount = 0;
        while (p != &tEnds)
        {
            Link_14005D510* const pNext = p->pNext;
            ((Line_14005D510*)p)->~Line_14005D510();
            sub_0000000140B3AC60()->Free(p);
            p = pNext;
        }
    }
};

struct LogFile_14005D510
{
    const char* szName;                     // 0x000
    char aUnknown008[0x320];
    Lines_14005D510 tQueue;                 // 0x328
    Lock_14005D510 tQueueLock;              // 0x340
    Lock_14005D510 tFileLock;               // 0x348
    File_14005D510 tFile;                   // 0x350
    std::atomic<bool> bPending;             // 0x358

    File_14005D510* GetFile()
    {
        if (!tFile.IsOpen())
        {
            if (sub_0000000140B4C340(&tFile, szName, 6, 0))
                return nullptr;
        }
        return &tFile;
    }
    bool Flush();
};

// Writes the queued lines to the log file, which it opens on first use.
// 0x000000014005D510
bool LogFile_14005D510::Flush()
{
    Guard_14005D510 tFileGuard(tFileLock);
    File_14005D510* const pFile = GetFile();
    if (!pFile)
        return false;
    Lines_14005D510 tLines;
    {
        Guard_14005D510 tQueueGuard(tQueueLock);
        tLines.Swap(tQueue);
        bPending = false;
    }
    for (Link_14005D510* p = tLines.tEnds.pNext; p != &tLines.tEnds; p = p->pNext)
    {
        Line_14005D510* const pLine = (Line_14005D510*)p;
        if (pFile->Write(pLine->sText.pData, (unsigned int)pLine->sText.nSize).nCode)
            return false;
    }
    pFile->Flush();
    return true;
}
