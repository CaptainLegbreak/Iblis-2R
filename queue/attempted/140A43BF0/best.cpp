// Flushes pending work if asked to, then adds the entry under the exclusive lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Store_0000000140A43BF0
{
    char unk0x00[0x30];
    _RTL_SRWLOCK tLock;   // 0x30
    char unk0x38[0x4A0];
    bool bFlushFirst;   // 0x4D8
};

void sub_0000000140A47090(Store_0000000140A43BF0* pThis);   // 0x0000000140A47090
// iblis: differs the same function, seen through the types this unit names
struct Unused_0000000140A43BF0 {};
void sub_0000000140A193D0(Unused_0000000140A43BF0 tUnused, char* p2, void* p3);   // 0x0000000140A193D0
// iblis: differs the first and fourth arguments are never read by the callee, and this caller leaves them unset

// 0x0000000140A43BF0
void sub_0000000140A43BF0(Store_0000000140A43BF0* pThis, char* pEntry, void* pValue)
{
    if (pThis->bFlushFirst)
    {
        sub_0000000140A47090(pThis);
    }
    AcquireSRWLockExclusive(&pThis->tLock);
    Unused_0000000140A43BF0 tUnused;
    sub_0000000140A193D0(tUnused, pEntry + 8, pValue);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
