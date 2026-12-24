#include <windows.h>
struct Bucket_140AF1510 { char unk[0x78]; };
struct Index_140AF1510 { char unk0x00[0x110]; unsigned int aCounts[16]; };
struct Table_140AF8CB0;
struct Storage_140AF1510
{
    char unk0x00[0x90];
    unsigned int nState;                    // 0x90
    char unk0x94[0x24];
    Index_140AF1510* pIndex;                // 0xB8
    char unk0xC0[0x48];
    Table_140AF8CB0* pTable;                // 0x108 (address taken)
    char unk0x110[0x110];
    Bucket_140AF1510 aBuckets[16];          // 0x220
    SRWLOCK aLocks[16];                     // 0x9A0
};
struct Context_140AF1510 { Storage_140AF1510* pStorage; };
typedef int (*Visitor_140AF4030)(void*, void*);
int sub_0000000140AF1610(void* pEntry, void* pContext); // 0x140AF1610
// iblis: differs this unit's own types for the same values
unsigned int sub_0000000140AF8CB0(void* pTable, unsigned int nBucket, unsigned int nCount, Bucket_140AF1510* pBucket); // 0x140AF8CB0
// iblis: differs this unit's own types for the same values
unsigned int sub_0000000140AF4030(Bucket_140AF1510* pBucket, Visitor_140AF4030 pfnVisit, void* pContext); // 0x140AF4030

// 0x140AF1510
unsigned int sub_0000000140AF1510(Context_140AF1510* pContext)
{
    Storage_140AF1510* pStorage = pContext->pStorage;
    for (unsigned int i = 0; i < 16; ++i) {
        struct { SRWLOCK* v; } pLock = { &pStorage->aLocks[i] };
        AcquireSRWLockExclusive(pLock.v);
        unsigned int nState = pStorage->nState;
        if (nState == 3 || !(nState == 2 || nState == 3 || nState == 4 || nState == 5)) {
            unsigned int nCount = pStorage->pIndex->aCounts[i];
            unsigned int nResult = sub_0000000140AF8CB0(&pStorage->pTable, i, nCount, &pStorage->aBuckets[i]);
            if (nResult) {
                ReleaseSRWLockExclusive(pLock.v);
                return nResult;
            }
        }
        unsigned int nResult = sub_0000000140AF4030(&pStorage->aBuckets[i], sub_0000000140AF1610, pContext);
        if (nResult) {
            ReleaseSRWLockExclusive(pLock.v);
            return nResult;
        }
        ReleaseSRWLockExclusive(pLock.v);
    }
    return 0;
}
