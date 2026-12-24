struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Entry_140E77270
{
    void* pKey;                 // 0x00
    void* pUnknown08;           // 0x08
    void* pUnknown10;           // 0x10
};

struct Registry_140E77270
{
    char aUnknown000[0x208];
    _RTL_SRWLOCK lock;                  // 0x208
    Entry_140E77270** ppChunks;         // 0x210
    void* pUnknown218;                  // 0x218
    unsigned int nChunks;               // 0x220
};

inline Entry_140E77270* FindLocked(Registry_140E77270* pThis, void* pKey)
{
    unsigned int nCount = pThis->nChunks << 7;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Entry_140E77270* pEntry = &pThis->ppChunks[i >> 7][i & 0x7F];
        if (pEntry->pKey == pKey)
            return pEntry;
    }
    return 0;
}

struct SharedLock_140E77270
{
    _RTL_SRWLOCK* pLock;
    explicit SharedLock_140E77270(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockShared(pLock); }
    ~SharedLock_140E77270() { ReleaseSRWLockShared(pLock); }
};

// 0x0000000140E77270
Entry_140E77270* sub_0000000140E77270(Registry_140E77270* pThis, void* pKey)
{
    SharedLock_140E77270 guard(&pThis->lock);
    return FindLocked(pThis, pKey);
}
