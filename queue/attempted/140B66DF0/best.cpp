extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* hMutex);

struct Key_140B66DF0
{
    unsigned char aBytes[9];
};

inline int Bucket(const Key_140B66DF0* const pk)
{
    unsigned int nHash_ = 0; unsigned int* const ph = &nHash_;
#define nHash (*ph)
    for (int i = 8; i >= 0; --i)
        nHash = pk->aBytes[i] ^ nHash;
    return (nHash ^ (nHash >> 4)) & 0xF;
}

struct Mutex_140B66DF0
{
    void* hMutex;                           // 0x00
};
inline void Unlock(Mutex_140B66DF0* pMutex, unsigned int nMode)
{
    if (nMode != 4 && nMode != 5)
        ReleaseMutex(pMutex->hMutex);
}

bool sub_0000000140B658C0(Mutex_140B66DF0* pMutex, int nMode);   // 0x0000000140B658C0

struct IndexStorage_140B66DF0
{
    char pad_0000[0x38];
    unsigned int nMode;                     // 0x38
    char pad_003C[0x6C];
    Mutex_140B66DF0 tMutex;                 // 0xA8
    char pad_00B0[0x898];
    void* aLocks[16];                       // 0x948

    int sub_0000000140B66DF0(const Key_140B66DF0* pKey);   // 0x0000000140B66DF0
};
int sub_0000000140B66F00(IndexStorage_140B66DF0* pThis, const Key_140B66DF0* pKey);   // 0x0000000140B66F00

// Handles one key under the lock of its table; the result is the library's error code.
// 0x0000000140B66DF0
int IndexStorage_140B66DF0::sub_0000000140B66DF0(const Key_140B66DF0* pKey)
{
    if (nMode == 2)
        return 5;
    if (!sub_0000000140B658C0(&tMutex, nMode))
        return 11;
    const Key_140B66DF0 tKey = *pKey;
    const unsigned long long nBucket = Bucket(&tKey);
    void** pLock = &aLocks[nBucket];
    AcquireSRWLockExclusive(pLock);
    const int nResult = sub_0000000140B66F00(this, &tKey);
    ReleaseSRWLockExclusive(pLock);
    Unlock(&tMutex, nMode);
    return nResult;
}
