// iblis: std:c++17
#include <atomic>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall GetQueuedCompletionStatusEx(void* hPort, void* pEntries, unsigned long nCount, unsigned long* pRemoved, unsigned long nMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __stdcall GetOverlappedResult(void* hFile, void* pOverlapped, unsigned long* pBytes, int bWait);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
void sub_0000000140BC7350(const char* szName);   // 0x0000000140BC7350
void sub_0000000140B75F70(unsigned int nError, const char* szWhat);   // 0x0000000140B75F70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Reader_140B75A10;
typedef void (*Done_140B75A10)(void* pContext, Reader_140B75A10* pReader, void* pUser);

// A read under way; the system's OVERLAPPED comes first.
struct Request_140B75A10
{
    char aOverlapped[0x20];                 // 0x00
    void* hFile;                            // 0x20
    void* hEvent;                           // 0x28
    unsigned long nError;                   // 0x30
    unsigned long nBytes;                   // 0x34
    char unk38[0x40 - 0x38];
    void* pUser;                            // 0x40
    Done_140B75A10 pfnDone;                 // 0x48
    void* pContext;                         // 0x50
    unsigned int nWanted;                   // 0x58
    unsigned long long nOffset;             // 0x60
    void* pDest;                            // 0x68
    char* pBuffer;                          // 0x70: whole pages, when the read had to be aligned
};
struct Entry_140B75A10
{
    unsigned long long nKey;                // 0x00
    Request_140B75A10* pRequest;            // 0x08
    unsigned long long nInternal;           // 0x10
    unsigned long nBytes;                   // 0x18
};
struct Reader_140B75A10
{
    IAllocator_415AEB00* pAllocator;        // 0x00
    void* p08;                              // 0x08
    void* hPort;                            // 0x10
    char unk18[0x30 - 0x18];
    std::atomic<bool> bStop;                // 0x30
};

inline void Finish_140B75A10(Reader_140B75A10* pReader, Request_140B75A10* pRequest)
{
    if (pRequest->nError == 997)
        pRequest->nError = GetOverlappedResult(pRequest->hFile, pRequest, &pRequest->nBytes, 0) ? 0 : GetLastError();
    if (pRequest->pDest && pRequest->pBuffer && pRequest->nBytes)
    {
        const unsigned int nBytes = pRequest->nWanted < pRequest->nBytes ? pRequest->nWanted : pRequest->nBytes;
        memcpy(pRequest->pDest, pRequest->pBuffer + (pRequest->nOffset - (pRequest->nOffset & ~0xFFFull)), nBytes);
    }
    pReader->pAllocator->Free(pRequest->pBuffer);
    pRequest->pBuffer = nullptr;
    const Done_140B75A10 pfnDone = pRequest->pfnDone;
    void* const pContext = pRequest->pContext;
    void* const pUser = pRequest->pUser;
    SetEvent(pRequest->hEvent);
    if (pfnDone)
        pfnDone(pContext, pReader, pUser);
}

// The thread that finishes reads: waits for the port, copies what was read to where it was asked for, and calls back.
// 0x0000000140B75A10
unsigned int sub_0000000140B75A10(Reader_140B75A10* pReader)
{
    sub_0000000140BC7350("AIO Thread");
    do
    {
        Entry_140B75A10 aEntries[4];
        unsigned long nEntries = 0;
        if (!GetQueuedCompletionStatusEx(pReader->hPort, aEntries, 4, &nEntries, 2, 0))
        {
            if (GetLastError() != 0x102)
            {
                sub_0000000140B75F70(GetLastError(), "AIO Thread failed to dequeue completion status.");
                break;
            }
        }
        else
        {
            for (unsigned long i = 0; i < nEntries; ++i)
            {
                const Entry_140B75A10 tEntry = aEntries[i];
                if (tEntry.nKey == 1)
                    Finish_140B75A10(pReader, tEntry.pRequest);
            }
        }
    } while (!pReader->bStop);
    return 0;
}
