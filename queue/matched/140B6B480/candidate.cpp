#include <windows.h>
struct Bucket_140B6B480 { char unk[0x78]; };
struct Index_140B6B480 { char unk0x00[0x110]; unsigned int aCounts[16]; };
struct Table_140B72C20;
struct Storage_140B6B480
{
    char unk0x00[0x90];
    unsigned int nState;                    // 0x90
    char unk0x94[0x24];
    Index_140B6B480* pIndex;                // 0xB8
    char unk0xC0[0x48];
    Table_140B72C20* pTable;                // 0x108 (address taken)
    char unk0x110[0x110];
    Bucket_140B6B480 aBuckets[16];          // 0x220
    SRWLOCK aLocks[16];                     // 0x9A0
};
struct Context_140B6B480 { Storage_140B6B480* pStorage; };
typedef int (*Visitor_140B6DFA0)(void*, void*);
int sub_0000000140B6B580(void* pEntry, void* pContext); // 0x140B6B580
// iblis: differs this unit's own types for the same values
unsigned int sub_0000000140B72C20(void* pTable, unsigned int nBucket, unsigned int nCount, Bucket_140B6B480* pBucket); // 0x140B72C20
// iblis: differs this unit's own types for the same values
unsigned int sub_0000000140B6DFA0(Bucket_140B6B480* pBucket, Visitor_140B6DFA0 pfnVisit, void* pContext); // 0x140B6DFA0

// 0x140B6B480
unsigned int sub_0000000140B6B480(Context_140B6B480* pContext)
{
    Storage_140B6B480* pStorage = pContext->pStorage;
    for (unsigned int i = 0; i < 16; ++i) {
        struct { SRWLOCK* v; } pLock = { &pStorage->aLocks[i] };
        AcquireSRWLockExclusive(pLock.v);
        unsigned int nState = pStorage->nState;
        if (nState == 3 || !(nState == 2 || nState == 3 || nState == 4 || nState == 5)) {
            unsigned int nCount = pStorage->pIndex->aCounts[i];
            unsigned int nResult = sub_0000000140B72C20(&pStorage->pTable, i, nCount, &pStorage->aBuckets[i]);
            if (nResult) {
                ReleaseSRWLockExclusive(pLock.v);
                return nResult;
            }
        }
        unsigned int nResult = sub_0000000140B6DFA0(&pStorage->aBuckets[i], sub_0000000140B6B580, pContext);
        if (nResult) {
            ReleaseSRWLockExclusive(pLock.v);
            return nResult;
        }
        ReleaseSRWLockExclusive(pLock.v);
    }
    return 0;
}
