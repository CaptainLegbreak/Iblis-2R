// iblis: std:c++17
// Starts an asynchronous file read: makes a request with its own completion event and a new id, reads through a
// sector-aligned bounce buffer when the file is unbuffered and the caller's range is not aligned, files the request
// under its id and issues ReadFile. A failure to start is posted to the completion port as a finished request.
#include <new>
#include <intrin.h>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern "C" __declspec(dllimport) void* CreateEventA(void* pAttributes, int bManualReset, int bInitialState, const char* szName);
extern "C" __declspec(dllimport) int ReadFile(void* hFile, void* pBuffer, unsigned long nToRead, unsigned long* pRead, void* pOverlapped);
extern "C" __declspec(dllimport) int PostQueuedCompletionStatus(void* hPort, unsigned long nBytes, unsigned long long nKey, void* pOverlapped);

void sub_0000000140B75F70(unsigned int nError, const char* szWhat);   // 0x0000000140B75F70
extern const unsigned long long g_00000001416A7CD8;   // 0x00000001416A7CD8
extern volatile long long g_0000000141E538A8;   // 0x0000000141E53908

struct Allocator_140B2E440
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
struct Entry_140B2E440
{
    unsigned long long nKey;                // 0x00
    void* pValue;                           // 0x08
};
struct InsertResult_140B75BD0
{
    Entry_140B2E440* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};
struct Index_140B2E440
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B2E440* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B2E440* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28
    InsertResult_140B75BD0* InsertOrAssign(InsertResult_140B75BD0* pResult, const unsigned long long& rKey, void* const& rValue);   // 0x0000000140B75BD0
};

struct Request_140B751A0
{
    unsigned long long nInternal;           // 0x00
    unsigned long long nInternalHigh;       // 0x08
    unsigned int nOffsetLow;                // 0x10
    unsigned int nOffsetHigh;               // 0x14
    void* hOverlappedEvent;                 // 0x18
    void* hFile;                            // 0x20
    void* hEvent;                           // 0x28
    unsigned int nResult;                   // 0x30
    unsigned int nTransferred;              // 0x34
    bool bRead;                             // 0x38
    unsigned long long nId;                 // 0x40
    unsigned long long nUser0;              // 0x48
    unsigned long long nUser1;              // 0x50
    unsigned int nSize;                     // 0x58
    unsigned long long nOffset;             // 0x60
    void* pBuffer;                          // 0x68
    void* pBounce;                          // 0x70
};

struct Files_140B751A0
{
    Allocator_140B2E440* pAllocator;        // 0x00
    bool bBuffered;                         // 0x08
    void* hPort;                            // 0x10
    char unk0x18[0x20];
    _RTL_SRWLOCK tLock;                     // 0x38
    Index_140B2E440 tRequests;              // 0x40

    unsigned long long sub_0000000140B751A0(void* const* phFile, void* pBuffer, unsigned long long nOffset, unsigned int nSize, unsigned long long nUser0, unsigned long long nUser1);
};

// 0x0000000140B751A0
unsigned long long Files_140B751A0::sub_0000000140B751A0(void* const* phFile, void* pBuffer, unsigned long long nOffset, unsigned int nSize, unsigned long long nUser0, unsigned long long nUser1)
{
    unsigned int nReadSize = nSize;
    void* pReadBuffer = pBuffer;
    void* hEvent = CreateEventA(nullptr, 1, 0, nullptr);
    if (hEvent == (void*)-1)
    {
        sub_0000000140B75F70(GetLastError(), "Failed to create overlap completion event.");
        return g_00000001416A7CD8;
    }
    Request_140B751A0* pRequest = new (pAllocator->Alloc(sizeof(Request_140B751A0), 8)) Request_140B751A0();
    void* pValue = pRequest;
    pRequest->hFile = *phFile;
    pRequest->hEvent = hEvent;
    pRequest->nResult = 0x3E5;
    pRequest->nId = _InterlockedIncrement64(&g_0000000141E538A8);
    pRequest->nUser0 = nUser0;
    pRequest->nUser1 = nUser1;
    pRequest->nSize = nSize;
    pRequest->nOffset = nOffset;
    pRequest->pBuffer = pBuffer;
    pRequest->pBounce = nullptr;
    pRequest->bRead = true;
    unsigned long long nReadOffset = nOffset;
    if (!bBuffered)
    {
        nReadOffset = nOffset & 0xFFFFFFFFFFFFF000ull;
        nReadSize = (nSize + 0xFFF + (unsigned int)(nOffset - nReadOffset)) & 0xFFFFF000;
        if (nReadOffset != nOffset || nReadSize != nSize || ((unsigned long long)pBuffer & 0xFFF) != 0)
        {
            pReadBuffer = pAllocator->Alloc(nReadSize, 0x1000);
            pRequest->pBounce = pReadBuffer;
        }
    }
    pRequest->nOffsetLow = (unsigned int)nReadOffset;
    pRequest->nOffsetHigh = (unsigned int)(nReadOffset >> 32);
    AcquireSRWLockExclusive(&tLock);
    InsertResult_140B75BD0 tResult;
    tRequests.InsertOrAssign(&tResult, pRequest->nId, pValue);
    ReleaseSRWLockExclusive(&tLock);
    const unsigned long long nId = pRequest->nId;
    unsigned long nRead = 0;
    if (!ReadFile(pRequest->hFile, pReadBuffer, nReadSize, &nRead, pRequest))
    {
        const unsigned int nError = GetLastError();
        if (nError != 0x3E5)
        {
            if (nError != 0x26)
                sub_0000000140B75F70(GetLastError(), "Failed to initiate file read.");
            pRequest->nResult = nError;
            pRequest->nTransferred = nRead;
            PostQueuedCompletionStatus(hPort, nRead, 1, pRequest);
        }
    }
    return nId;
}
