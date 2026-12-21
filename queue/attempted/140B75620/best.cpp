struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

// The unnamed import slot 0x1415DC3D8 is CancelIoEx, read from what it does: it is handed a request's file handle
// (skipped when it is INVALID_HANDLE_VALUE) and the request itself, which starts with its 32-byte OVERLAPPED; its
// slot sits beside SetFilePointer and SetEndOfFile, and its name entry has room for a 10-character name.
struct _OVERLAPPED_140B75620 { char aData[0x20]; };
extern "C" __declspec(dllimport) int CancelIoEx(void* hFile, _OVERLAPPED_140B75620* pOverlapped);

struct SharedLockGuard_140B75620
{
    _RTL_SRWLOCK* pLock;
    SharedLockGuard_140B75620(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_140B75620() { ReleaseSRWLockShared(pLock); }
};

// An outstanding file request: its OVERLAPPED first, then the file it was issued on.
struct Request_140B75620
{
    _OVERLAPPED_140B75620 tOverlapped;      // 0x00
    void* hFile;                            // 0x20
};

struct Entry_140B75620
{
    unsigned long long nKey;                // 0x00
    Request_140B75620* pValue;              // 0x08
};

static __forceinline unsigned long long HashKey_140B75620(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return (unsigned int)h ^ (h >> 33);
}

// An index-chained hash map: bucket heads and next links are entry indices, -1 ends a chain.
struct Map_140B75620
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B75620* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    unsigned long long nSize;               // 0x18
    unsigned int nBucketCount;              // 0x20

    Entry_140B75620* Find(unsigned long long nKey)
    {
        unsigned long long nHash = HashKey_140B75620(nKey);
        if (!pBuckets)
            return nullptr;
        unsigned int nIndex = pBuckets[nHash & (nBucketCount - 1)];
        for (; nIndex != 0xFFFFFFFF; nIndex = pNext[nIndex])
        {
            if (pEntries[nIndex].nKey == nKey)
                break;
        }
        if (nIndex == 0xFFFFFFFF)
            return nullptr;
        return &pEntries[nIndex];
    }
};

struct Owner_140B75620
{
    char unk0x00[0x38];
    _RTL_SRWLOCK tLock;                     // 0x38
    Map_140B75620 tRequests;                // 0x40
};

// Cancels the outstanding file request filed under nKey. Returns true when there is none.
// 0x0000000140B75620
bool sub_0000000140B75620(Owner_140B75620* pThis, unsigned long long nKey)
{
    Request_140B75620* pRequest;
    {
        SharedLockGuard_140B75620 tGuard(&pThis->tLock);
        Entry_140B75620* pEntry = pThis->tRequests.Find(nKey);
        if (!pEntry)
            return true;
        pRequest = pEntry->pValue;
    }
    if (!pRequest)
        return true;
    if (pRequest->hFile != (void*)-1)
        CancelIoEx(pRequest->hFile, &pRequest->tOverlapped);
    return false;
}
