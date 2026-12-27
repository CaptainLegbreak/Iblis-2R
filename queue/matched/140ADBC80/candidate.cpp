#include <windows.h>

long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140AB8630(void* pHeap, void* pMemory);   // 0x0000000140AB8630
// iblis: differs the heap comes first, the memory that it gets back second
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
// iblis: differs this unit's own types for the same values
extern const char* g_0000000141C2D480[];   // 0x0000000141C2D480

struct FileWriter_140ADBC80;

struct WriteRequest_140ADBC80
{
    FileWriter_140ADBC80* pWriter;          // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C
    void* pOnWritten;                       // 0x10
    char* pBuffer;                          // 0x18
};

// Runs a request's own callback on the worker threads.
struct sub_0000000140ADB730_Object;
void sub_0000000140ADB730(sub_0000000140ADB730_Object* pRequest);   // 0x0000000140ADB730

struct WorkQueue_140ADBC80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfnWork)(void*), void* pArgument);
};

struct Context_140ADBC80
{
    char unk0x000[0x890];
    char tHeap[0xA00 - 0x890];              // 0x890
    WorkQueue_140ADBC80* pQueue;            // 0xA00
};

struct Lock_140ADBC80
{
    CRITICAL_SECTION tSection;

    void Enter() { EnterCriticalSection(&tSection); }
    void Leave() { LeaveCriticalSection(&tSection); }
};

struct Block_140ADBC80
{
    unsigned int nOffset;
    unsigned int nSize;
};

struct BlockList_140ADBC80
{
    void* pAllocator;                       // 0x00
    Block_140ADBC80* pData;                 // 0x08
    int nCount;                             // 0x10
    int nCapacity;                          // 0x14

    Block_140ADBC80* data() { return pData; }
    int size() const { return nCount; }
};

struct FileWriter_140ADBC80
{
    char unk0x000[0x18];
    BlockList_140ADBC80 tBlocks;            // 0x018
    char tRequests[0xC8 - 0x30];            // 0x030
    Lock_140ADBC80 tLock;                   // 0x0C8
    Context_140ADBC80* pContext;            // 0x0F0
    unsigned char aKey[0x10];               // 0x0F8
    char unk0x108[0x158 - 0x108];
    void (*pfnDone)(void*, unsigned char, Block_140ADBC80*, int);   // 0x158
    void* pDoneArgument;                    // 0x160
    char unk0x168[0x174 - 0x168];
    unsigned char nResult;                  // 0x174
    char unk0x175[0x178 - 0x175];
    unsigned int nPending;                  // 0x178

    bool sub_0000000140ADBE10();   // 0x0000000140ADBE10

    void FreeRequest(WriteRequest_140ADBC80* pRequest)
    {
        sub_0000000140AB8630(pContext->tHeap, pRequest->pBuffer);
        --nPending;
        sub_0000000140B4DDE0(tRequests, (char*)pRequest);
    }

    void OnWritten(WriteRequest_140ADBC80* pRequest, unsigned char nError)
    {
        tLock.Enter();
        if (nError)
        {
            if (nError == 10 || nError == 11 || !nResult)
                nResult = nError;
            char szKey[0x21];
            sub_0000000140B4BD10(szKey, sizeof(szKey), pRequest->pWriter->aKey, sizeof(pRequest->pWriter->aKey));
            sub_0000000140B57020("tact", 4, "<>", 0, "Failed to write streamed file data (%u, %u) for key '%s'. Error (%u): %s",
                pRequest->nOffset, pRequest->nSize, szKey, (unsigned int)nError, g_0000000141C2D480[nError]);
        }
        if (pRequest->pOnWritten && !nError)
        {
            tLock.Leave();
            pContext->pQueue->Post((void (*)(void*))sub_0000000140ADB730, pRequest);
            return;
        }
        FreeRequest(pRequest);
        const bool bFinished = sub_0000000140ADBE10();
        tLock.Leave();
        if (bFinished && pfnDone)
            pfnDone(pDoneArgument, nResult, tBlocks.data(), tBlocks.size());
    }
};

// Ends one write of a streamed file: keeps and logs its error, hands a request with its own callback to the work queue,
// frees any other request, and calls the file's own callback once the last write is done.
// 0x0000000140ADBC80
void sub_0000000140ADBC80(WriteRequest_140ADBC80* pRequest, unsigned char nError)
{
    pRequest->pWriter->OnWritten(pRequest, nError);
}
