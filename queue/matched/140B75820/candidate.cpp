// Waits for a file request to finish, gives the number of bytes it moved and forgets the request.
// Returns 0, an error (6: fewer bytes than asked for), or 1 when there is no such request.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) unsigned long WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern "C" __declspec(dllimport) int CloseHandle(void* hObject);

unsigned char sub_0000000140B74B50(unsigned int nResult);   // 0x0000000140B74B50

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Request_140B75820
{
    char unk0x00[0x28];
    void* hEvent;                           // 0x28
    unsigned int nResult;                   // 0x30
    unsigned int nTransferred;              // 0x34
    char unk0x38[0x20];
    unsigned int nSize;                     // 0x58
};

struct Entry_140B75E00
{
    unsigned long long nKey;                // 0x00
    Request_140B75820* nValue;              // 0x08
};

// A hash index over a dense array of entries: chains of 32-bit indices, 0xFFFFFFFF ending each.
struct Index_140B75E00
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B75E00* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    static unsigned int Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return (unsigned int)k;
    }
    __forceinline unsigned int FindIndex(unsigned long long nKey) const
    {
        const unsigned int nHash = Hash(nKey);
        if (!pBuckets)
            return 0xFFFFFFFF;
        unsigned int nIndex = pBuckets[nHash & (nBuckets - 1)];
        while (nIndex != 0xFFFFFFFF && pEntries[nIndex].nKey != nKey)
            nIndex = pNext[nIndex];
        return nIndex;
    }
    __forceinline Entry_140B75E00* Find(unsigned long long nKey) const
    {
        const unsigned int nIndex = FindIndex(nKey);
        return nIndex != 0xFFFFFFFF ? &pEntries[nIndex] : nullptr;
    }
    bool sub_0000000140B75E00(const unsigned long long& nKey);   // 0x0000000140B75E00
};

struct SharedLock_140B75820
{
    _RTL_SRWLOCK* pLock;
    SharedLock_140B75820(_RTL_SRWLOCK& t) : pLock(&t) { AcquireSRWLockShared(pLock); }
    ~SharedLock_140B75820() { ReleaseSRWLockShared(pLock); }
};
struct Files_140B75820
{
    IAllocator* pAllocator;                 // 0x00
    char unk0x08[0x30];
    _RTL_SRWLOCK tLock;                     // 0x38
    Index_140B75E00 tRequests;              // 0x40

    __forceinline Request_140B75820* FindRequest(unsigned long long nId)
    {
        SharedLock_140B75820 tGuard(tLock);
        Entry_140B75E00* pEntry = tRequests.Find(nId);
        return pEntry ? pEntry->nValue : nullptr;
    }
    unsigned char sub_0000000140B75820(unsigned long long nId, unsigned int* pTransferred);
};

// 0x0000000140B75820
unsigned char Files_140B75820::sub_0000000140B75820(unsigned long long nId, unsigned int* pTransferred)
{
    struct Key_140B75820 { unsigned long long nValue; };
    Key_140B75820 tKey;
    tKey.nValue = nId;
    unsigned long long& nKey = tKey.nValue;
    Request_140B75820* pRequest = FindRequest(nKey);
    if (!pRequest)
        return 1;
    unsigned char nResult = sub_0000000140B74B50(WaitForSingleObject(pRequest->hEvent, 0xFFFFFFFF) == 0 ? pRequest->nResult : GetLastError());
    int nSize = pRequest->nSize;
    const unsigned int nTransferred = pRequest->nTransferred < nSize ? pRequest->nTransferred : nSize;
    *pTransferred = nTransferred;
    if (nResult == 0 && nTransferred < nSize)
        nResult = 6;
    AcquireSRWLockExclusive(&tLock);
    Entry_140B75E00* pEntry = tRequests.Find(nKey);
    if (!pEntry)
    {
        ReleaseSRWLockExclusive(&tLock);
        return 1;
    }
    CloseHandle(pEntry->nValue->hEvent);
    pAllocator->Free(pEntry->nValue);
    tRequests.sub_0000000140B75E00(nId);
    ReleaseSRWLockExclusive(&tLock);
    return nResult;
}
