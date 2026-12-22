extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
// Hands a 9-byte key to 0x140B66F00 under its bucket's lock, inside the index writer lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* hMutex);

struct Key_140B66DF0
{
    unsigned char aBytes[9];
};
inline unsigned long long Fold_140B66DF0(unsigned long long nHash)
{
    return ((nHash >> 4) & 0xF) ^ (nHash & 0xF);
}
inline unsigned int GetBucket_140B66DF0(const Key_140B66DF0& tKey)
{
    const volatile unsigned char* p = tKey.aBytes;   // non-original: volatile keeps the byte reads apart
    unsigned int nHash = tKey.aBytes[8];
    nHash ^= p[7]; nHash ^= p[6]; nHash ^= p[5]; nHash ^= p[4]; nHash ^= p[3]; nHash ^= p[2]; nHash ^= p[1]; nHash ^= p[0];
    return Fold_140B66DF0(nHash);
}
struct Lock_140B658C0 { void* hMutex; };
bool sub_0000000140B658C0(Lock_140B658C0* pThis, unsigned int nMode);   // 0x0000000140B658C0

struct Owner_140B664A0
{
    unsigned char pad00[0x38];
    unsigned int nState;                    // 0x38
    unsigned char pad3C[0xA8 - 0x3C];
    Lock_140B658C0 tWriterLock;             // 0xA8
    unsigned char padB0[0x948 - 0xB0];
    _RTL_SRWLOCK aBucketLocks[16];          // 0x948
};
int sub_0000000140B66F00(Owner_140B664A0* pOwner, const unsigned char* pKey);   // 0x0000000140B66F00

inline void Unlock_140B66DF0(Lock_140B658C0* pLock, unsigned int nMode)
{
    if (nMode != 4 && nMode != 5)
        ReleaseMutex(pLock->hMutex);
}

// 0x0000000140B66DF0
int sub_0000000140B66DF0(Owner_140B664A0* pOwner, const Key_140B66DF0* pKey)
{
    if (pOwner->nState == 2)
        return 5;
    if (!sub_0000000140B658C0(&pOwner->tWriterLock, pOwner->nState))
        return 11;
    Key_140B66DF0 tKey = *pKey;
    _RTL_SRWLOCK* pLock = &pOwner->aBucketLocks[GetBucket_140B66DF0(tKey)];
    AcquireSRWLockExclusive(pLock);
    int nResult = sub_0000000140B66F00(pOwner, tKey.aBytes);
    ReleaseSRWLockExclusive(pLock);
    Unlock_140B66DF0(&pOwner->tWriterLock, pOwner->nState);
    return nResult;
}
