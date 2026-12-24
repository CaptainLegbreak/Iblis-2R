struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Owner_1409A33C0;
void sub_00000001409A3270(Owner_1409A33C0* pRing);   // 0x00000001409A3270
void sub_00000001409A32E0(void* p1, void* p2);   // 0x00000001409A32E0
void sub_00000001409A32F0(void* p1, void* p2);   // 0x00000001409A32F0

// A list of queued items with room for them inline. non-original: volatile keeps each list read after the
// previous list was emptied, as the original orders them (the lock around them is what orders them there).
struct Queue_14088FA30
{
    void** volatile ppItems;                // 0x00
    unsigned long long volatile nCount;     // 0x08
    char aInline[0x818 - 0x10];
};

struct Batcher_14088FA30
{
    _RTL_SRWLOCK tLock;                     // 0x0000
    Queue_14088FA30 tFirst;                 // 0x0008
    Queue_14088FA30 tSecond;                // 0x0820
    char pad1038[0x1070 - 0x1038];
    char tRing[0x48];                       // 0x1070
};
void sub_000000014088F8F0(Batcher_14088FA30* pThis);   // 0x000000014088F8F0

// Under the lock, hands the queued items of both lists to the ring (as kind 24 and kind 1) and empties the lists;
// then runs 0x14088F8F0 and visits the ring.
// 0x000000014088FA30
void sub_000000014088FA30(Batcher_14088FA30* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    void** pp = pThis->tFirst.ppItems;
    void** ppEnd = pp + pThis->tFirst.nCount;
    for (; pp != ppEnd; ++pp)
        sub_00000001409A32F0(pThis->tRing, *pp);
    pThis->tFirst.nCount = 0;
    pp = pThis->tSecond.ppItems;
    ppEnd = pp + pThis->tSecond.nCount;
    for (; pp != ppEnd; ++pp)
        sub_00000001409A32E0(pThis->tRing, *pp);
    pThis->tSecond.nCount = 0;
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_000000014088F8F0(pThis);
    sub_00000001409A3270((Owner_1409A33C0*)pThis->tRing);
}
