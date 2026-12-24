extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* hMutex);

struct Key_140AECE80
{
    unsigned char aBytes[9];
};

inline int Bucket(const Key_140AECE80* const pk)
{
    unsigned int nHash_ = 0; unsigned int* const ph = &nHash_;
#define nHash (*ph)
    for (int i = 8; i >= 0; --i)
        nHash = pk->aBytes[i] ^ nHash;
    return (nHash ^ (nHash >> 4)) & 0xF;
}

struct Mutex_140AECE80
{
    void* hMutex;                           // 0x00
};
inline void Unlock(Mutex_140AECE80* pMutex, unsigned int nMode)
{
    if (nMode != 4 && nMode != 5)
        ReleaseMutex(pMutex->hMutex);
}

bool sub_0000000140AEB950(Mutex_140AECE80* pMutex, int nMode);   // 0x0000000140AEB950

struct IndexStorage_140AECE80
{
    char pad_0000[0x38];
    unsigned int nMode;                     // 0x38
    char pad_003C[0x6C];
    Mutex_140AECE80 tMutex;                 // 0xA8
    char pad_00B0[0x898];
    void* aLocks[16];                       // 0x948

    int sub_0000000140AECE80(const Key_140AECE80* pKey);   // 0x0000000140AECE80
};
int sub_0000000140AECF90(IndexStorage_140AECE80* pThis, const Key_140AECE80* pKey);   // 0x0000000140AECF90

// Handles one key under the lock of its table; the result is the library's error code.
// 0x0000000140AECE80
int IndexStorage_140AECE80::sub_0000000140AECE80(const Key_140AECE80* pKey)
{
    if (nMode == 2)
        return 5;
    if (!sub_0000000140AEB950(&tMutex, nMode))
        return 11;
    const Key_140AECE80 tKey = *pKey;
    const unsigned long long nBucket = Bucket(&tKey);
    void** pLock = &aLocks[nBucket];
    AcquireSRWLockExclusive(pLock);
    const int nResult = sub_0000000140AECF90(this, &tKey);
    ReleaseSRWLockExclusive(pLock);
    Unlock(&tMutex, nMode);
    return nResult;
}
