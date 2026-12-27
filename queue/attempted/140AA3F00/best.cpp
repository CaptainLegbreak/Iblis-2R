// iblis: eh:sc
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock) noexcept(false);
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64() noexcept(false);

struct Archive_140AA3F00
{
    char unk0x00[0x294];
    unsigned int nPosition;                 // 0x294
};
struct File_140AA3F00
{
    char unk0x00[0x130];
    Archive_140AA3F00* pArchive;            // 0x130
};
struct Request_140AA3F00;
struct Link_140AA3F00
{
    Link_140AA3F00* pPrev;                  // 0x00
    Request_140AA3F00* pNext;               // 0x08
};
struct Request_140AA3F00
{
    Link_140AA3F00 tLink;                   // 0x00
    char unk0x10[8];
    File_140AA3F00* pFile;                  // 0x18
    char unk0x20[4];
    unsigned int nOffset;                   // 0x24
    long long nDueTime;                     // 0x28
    int bStreaming;                         // 0x30
    char unk0x34[0xC];
    void* pStream;                          // 0x40

    Request_140AA3F00* RawPrev() const { return tLink.pPrev->pPrev->pNext; }
};
inline int IsEnd(Request_140AA3F00* p)
{
    return !((unsigned long long)p & 1) && p != nullptr ? 0 : 1;
}
struct RequestList_140AA3F00
{
    char unk0x00[8];
    Link_140AA3F00 tLink;                   // 0x08

    Request_140AA3F00* Head()
    {
        Request_140AA3F00* p = tLink.pNext;
        return !IsEnd(p) ? p : nullptr;
    }
    Request_140AA3F00* RawNext(Request_140AA3F00* p) { return p->tLink.pNext; }
};
struct FileSystem_140AA3F00
{
    char unk0x0000[0x1428];
    _RTL_SRWLOCK tRequestLock;              // 0x1428
    RequestList_140AA3F00 tRequests;        // 0x1430
};
FileSystem_140AA3F00* sub_0000000140AA5090();   // 0x0000000140AA5090
// iblis: differs this unit's own view of the file system object; same registers and sizes

struct RequestLock_140AA3F00
{
    RequestLock_140AA3F00() noexcept { AcquireSRWLockExclusive(&sub_0000000140AA5090()->tRequestLock); }
    ~RequestLock_140AA3F00() { ReleaseSRWLockExclusive(&sub_0000000140AA5090()->tRequestLock); }
    char unk0x00;
    RequestList_140AA3F00* operator->() noexcept { return &sub_0000000140AA5090()->tRequests; }
};
inline Request_140AA3F00* Previous(Request_140AA3F00* p)
{

    return IsEnd((p->RawPrev())) ? nullptr : (p->RawPrev());
}
// A stream's requests are served in order: only its first one can be taken.
inline int IsFirstOfStream(Request_140AA3F00* pRequest)
{
    if (pRequest->pStream && Previous(pRequest) && pRequest->pStream == Previous(pRequest)->pStream)
        return 0;
    return 1;
}

// Finds the waiting read request that is nearest to the archive's read position, and the one that is due first.
// 0x0000000140AA3F00
void sub_0000000140AA3F00(Archive_140AA3F00* pLastArchive, unsigned int nLastLocation, Request_140AA3F00** ppNearest,
    Request_140AA3F00** ppNext, unsigned int* pnWait)
{
    *ppNearest = nullptr;
    *ppNext = nullptr;
    *pnWait = 0xFFFFFFFF;
    RequestLock_140AA3F00 tLock;
    unsigned int nBest = 0xFFFFFFFF;
    long long nNow = GetTickCount64();
    for (Request_140AA3F00 *pRequest = tLock->Head(), *pNextRequest = nullptr; IsEnd(pRequest) ? 0 : ((pNextRequest = tLock->RawNext(pRequest)), 1); pRequest = pNextRequest)
    {
        if (!IsFirstOfStream(pRequest))
            continue;
        unsigned int nPosition = 0;
        if (pRequest->pFile->pArchive && nLastLocation > pRequest->pFile->pArchive->nPosition)
            nPosition = nLastLocation - pRequest->pFile->pArchive->nPosition;
        unsigned int nDistance;
        if (pRequest->pFile->pArchive == pLastArchive)
        {
            if (pRequest->nOffset < nPosition)
                nDistance = pRequest->nOffset + 0x8000000;
            else
                nDistance = pRequest->nOffset - nPosition;
        }
        else
            nDistance = 0xFFFFFFFE;
        if (nDistance <= nBest)
        {
            nBest = nDistance;
            *ppNearest = pRequest;
        }
        long long nWait;
        if (nNow > pRequest->nDueTime)
            nWait = 0;
        else
            nWait = pRequest->nDueTime - nNow;
        if (pRequest->bStreaming)
            nWait = nWait < 1000 ? nWait : 1000;
        if (nWait <= *pnWait)
        {
            *pnWait = (unsigned int)nWait;
            *ppNext = pRequest;
        }
    }
}
