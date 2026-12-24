extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ByteVector_1400E84F0;
unsigned char* sub_000000014075C7B0(ByteVector_1400E84F0* pVector, unsigned char* pWhere, unsigned long long nCount, const unsigned char* pValue);   // 0x000000014075C7B0

struct Lock_14075C6F0
{
    void* pLock;                            // 0x00

    __forceinline void Enter() { AcquireSRWLockExclusive((_RTL_SRWLOCK*)this); }
    __forceinline void Leave() { ReleaseSRWLockExclusive((_RTL_SRWLOCK*)this); }
};
struct ScopedLock_14075C6F0
{
    Lock_14075C6F0* pLock;

    __forceinline ScopedLock_14075C6F0(Lock_14075C6F0& t) : pLock(&t) { t.Enter(); }
    __forceinline ~ScopedLock_14075C6F0() { pLock->Leave(); }
};

struct Bytes_14075C6F0
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline unsigned char* begin() { return pData; }
    __forceinline unsigned char* end() { return pData + nSize; }
    __forceinline unsigned char* erase(unsigned char* pFirst, unsigned char* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMove = end() - pLast;
            memmove(pFirst, pLast, nMove);
            nSize = pFirst + nMove - pData;
        }
        return pFirst;
    }
    __forceinline void resize(unsigned long long nNew, unsigned char nValue)
    {
        if (nNew < nSize)
            erase(begin() + nNew, end());
        else if (nNew > nSize)
            sub_000000014075C7B0((ByteVector_1400E84F0*)this, end(), nNew - nSize, &nValue);
    }
};

struct Buffer_14075C6F0
{
    Lock_14075C6F0 tLock;                   // 0x00
    Bytes_14075C6F0 tBytes;                 // 0x08
    char pad20[0x38];
    int nState;                             // 0x58

    unsigned int Write(const void* pSource, unsigned int nLength);
};

// Replaces the buffer's contents with a copy of the source, under the lock.
// 0x000000014075C6F0
unsigned int Buffer_14075C6F0::Write(const void* pSource, unsigned int nLength)
{
    ScopedLock_14075C6F0 tGuard(tLock);
    tBytes.resize(nLength, 0);
    memcpy(tBytes.pData, pSource, nLength);
    nState = 4;
    return nLength;
}
