struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Heap_14064B570
{
    unsigned char aUnknown00[0x28];
    _RTL_SRWLOCK tLock;
};

// 0x000000014064B570
unsigned long long sub_000000014064B570(Heap_14064B570* pHeap, void* pBlock)
{
    AcquireSRWLockExclusive(&pHeap->tLock);
    unsigned long long nSize = 0;
    if (pBlock)
        nSize = ((unsigned long long*)pBlock)[-1] & ~3ull;
    ReleaseSRWLockExclusive(&pHeap->tLock);
    return nSize;
}
