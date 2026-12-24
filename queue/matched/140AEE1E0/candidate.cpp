#include <windows.h>
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct ScopedLock_140AEE1E0
{
    SRWLOCK* pLock;
    explicit ScopedLock_140AEE1E0(SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~ScopedLock_140AEE1E0() { ReleaseSRWLockExclusive(pLock); }
};

struct Owner_140AEC530
{
    char unk0x000[0x948];
    SRWLOCK aLocks[16];                     // 0x948
};
int sub_0000000140AEE5A0(Owner_140AEC530* pOwner, unsigned int nBucket, const unsigned char* pKey, unsigned char nMode, void* pArg5, void* pArg6);   // 0x0000000140AEE5A0
unsigned int sub_0000000140AED480(void* pTable);   // 0x0000000140AED480

// A key's place in the storage: the segment is in the bits from 30 up.
struct Place_140AEE1E0
{
    unsigned long long nOffset;             // 0x00
    unsigned int nSize;                     // 0x08
    Place_140AEE1E0(unsigned long long o, unsigned int s) : nOffset(o), nSize(s) {}
};
struct Key_140AEE1E0
{
    unsigned char aBytes[9];
};

// Gives a new segment its 16 header keys, one to a bucket, and writes the key mapping table out.
// 0x0000000140AEE1E0
int sub_0000000140AEE1E0(Owner_140AEC530* pOwner, unsigned int nSegment, const Key_140AEE1E0* pKeys)
{
    const unsigned long long nBase = (unsigned long long)nSegment << 30;
    for (unsigned int i = 0; i < 16; ++i)
    {
        SRWLOCK* const pLock = &pOwner->aLocks[i];
        Place_140AEE1E0 tPlace(nBase + i * 0x1E, 0x1E);
        int nResult;
        AcquireSRWLockExclusive(pLock);
        nResult = sub_0000000140AEE5A0(pOwner, i, pKeys[i].aBytes, 1, &tPlace, nullptr);
        ReleaseSRWLockExclusive(pLock);
        if (nResult)
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Failed to update segment header key for segment %u. Error (%u): %s", nSegment, nResult, g_0000000141C2D560[(unsigned int)nResult]);
            return nResult;
        }
    }
    const unsigned int nFlushed = sub_0000000140AED480(pOwner);
    if (nFlushed)
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to flush key mapping table after the creation of a new segment. Error (%u): %s", nFlushed, g_0000000141C2D560[nFlushed]);
        return nFlushed;
    }
    return 0;
}
