// Picks one of 16 buckets from a 9-byte key (its bytes xored and folded), locks that bucket, in some states first
// offers the key to 0x140B72C20, then hands a copy of the key to the bucket's worker under the lock.
#include <windows.h>
struct Bucket_140B664A0
{
    unsigned char aData[0x78];
};
struct Config_140B664A0
{
    unsigned char pad00[0x110];
    unsigned int aBucketValue[16];          // 0x110
};
struct Key_140B66C60
{
    unsigned char aBytes[9];                // 0x00
};
struct Owner_140B66C60
{
    unsigned char pad00[0x38];
    int nState;                             // 0x38
    unsigned char pad3C[0x60 - 0x3C];
    Config_140B664A0* pConfig;              // 0x60
    unsigned char pad68[0xB0 - 0x68];
    unsigned char aFilter[0x1C8 - 0xB0];    // 0xB0
    Bucket_140B664A0 aBuckets[16];          // 0x1C8
    SRWLOCK aLocks[16];                     // 0x948
};
int sub_0000000140B72C20(void* pFilter, unsigned int nBucket, unsigned int nValue, Bucket_140B664A0* pBucket);   // 0x0000000140B72C20
// iblis: differs the others declare it as int(Tables_140B72C20*,unsigned int,unsigned int,Worker_140B6DA80*), this function needs the members
struct Worker_140B6DC70
{
    int sub_0000000140B6DC70(void* pArg2, bool bArg3, void* pArg4, int nArg5, void* pArg6, void* pArg7);   // 0x0000000140B6DC70
};

// 0x0000000140B66C60
int sub_0000000140B66C60(Owner_140B66C60* pOwner, const unsigned char* pKey, void* pUnused, bool bFlag, void* pArg5, int nArg6, void* pArg7, void* pArg8)
{
    unsigned int nHash = pKey[8] ^ pKey[7] ^ pKey[6] ^ pKey[5] ^ pKey[4] ^ pKey[3] ^ pKey[2] ^ pKey[1] ^ pKey[0];
    unsigned int nBucket = ((nHash >> 4) ^ nHash) & 0xF;
    SRWLOCK* pLock = &pOwner->aLocks[nBucket];
    struct G { SRWLOCK* p; G(SRWLOCK* q) : p(q) { AcquireSRWLockExclusive(p); } ~G() { ReleaseSRWLockExclusive(p); } } g(pLock);
    int nState = pOwner->nState;
    if (((nState - 2) & ~3) != 0 || nState == 3)
    {
        unsigned int nValue = pOwner->pConfig->aBucketValue[nBucket];
        int nResult = sub_0000000140B72C20(pOwner->aFilter, nBucket, nValue, &pOwner->aBuckets[nBucket]);
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only settles registers or operand order (ordinary forms were tried first)
        if (nResult != 0)
            return nResult;
    }
    Key_140B66C60 tKey = *(const Key_140B66C60*)pKey;
    return ((Worker_140B6DC70*)&pOwner->aBuckets[nBucket])->sub_0000000140B6DC70(&tKey, bFlag, pArg5, nArg6, pArg7, pArg8);
}
