// Flushes pending work if asked to, then adds the entry under the exclusive lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Store_00000001409D0F00
{
    char unk0x00[0x30];
    _RTL_SRWLOCK tLock;   // 0x30
    char unk0x38[0x4A0];
    bool bFlushFirst;   // 0x4D8
};

// The worker side of the same object.
struct Worker_00000001409D43A0
{
    void WaitAll();   // 0x00000001409D43A0
};
struct Unused_00000001409D0F00 {};
void sub_00000001409A67C0(Unused_00000001409D0F00 tUnused, char* p2, void* p3);   // 0x00000001409A67C0
// iblis: differs the first and fourth arguments are never read by the callee, and this caller leaves them unset

// 0x00000001409D0F00
void sub_00000001409D0F00(Store_00000001409D0F00* pThis, char* pEntry, void* pValue)
{
    if (pThis->bFlushFirst)
    {
        reinterpret_cast<Worker_00000001409D43A0*>(pThis)->WaitAll();
    }
    AcquireSRWLockExclusive(&pThis->tLock);
    Unused_00000001409D0F00 tUnused;
    sub_00000001409A67C0(tUnused, pEntry + 8, pValue);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
