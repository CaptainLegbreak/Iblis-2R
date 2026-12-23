struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Owner_140A15FD0;
void sub_0000000140A15E80(Owner_140A15FD0* pRing);   // 0x0000000140A15E80
void sub_0000000140A15EF0(void* p1, void* p2);   // 0x0000000140A15EF0
void sub_0000000140A15F00(void* p1, void* p2);   // 0x0000000140A15F00

// A list of queued items with room for them inline. non-original: volatile keeps each list read after the
// previous list was emptied, as the original orders them (the lock around them is what orders them there).
struct Queue_140900FD0
{
    void** volatile ppItems;                // 0x00
    unsigned long long volatile nCount;     // 0x08
    char aInline[0x818 - 0x10];
};

struct Batcher_140900FD0
{
    _RTL_SRWLOCK tLock;                     // 0x0000
    Queue_140900FD0 tFirst;                 // 0x0008
    Queue_140900FD0 tSecond;                // 0x0820
    char pad1038[0x1070 - 0x1038];
    char tRing[0x48];                       // 0x1070
};
void sub_0000000140900E90(Batcher_140900FD0* pThis);   // 0x0000000140900E90

// Under the lock, hands the queued items of both lists to the ring (as kind 24 and kind 1) and empties the lists;
// then runs 0x140900E90 and visits the ring.
// 0x0000000140900FD0
void sub_0000000140900FD0(Batcher_140900FD0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    void** pp = pThis->tFirst.ppItems;
    void** ppEnd = pp + pThis->tFirst.nCount;
    for (; pp != ppEnd; ++pp)
        sub_0000000140A15F00(pThis->tRing, *pp);
    pThis->tFirst.nCount = 0;
    pp = pThis->tSecond.ppItems;
    ppEnd = pp + pThis->tSecond.nCount;
    for (; pp != ppEnd; ++pp)
        sub_0000000140A15EF0(pThis->tRing, *pp);
    pThis->tSecond.nCount = 0;
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_0000000140900E90(pThis);
    sub_0000000140A15E80((Owner_140A15FD0*)pThis->tRing);
}
