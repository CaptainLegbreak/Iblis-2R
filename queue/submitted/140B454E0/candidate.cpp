struct _RTL_SRWLOCK { void* Ptr; };
// The import slots 0x1415DCA00/0x1415DCA08 are AcquireSRWLockShared/ReleaseSRWLockShared: they sit just before the
// exclusive pair at 0x1415DCA10/0x1415DCA18, always come as an acquire/release pair around reads of the data next to
// an 8-byte lock (0x1400B55D3 reads a string's pointer and size under it), and the same lock fields (+0xD0 in the
// 0x140B4xxxx objects) are taken with the exclusive pair where the code writes.
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct SharedLockGuard_140B454E0
{
    _RTL_SRWLOCK* pLock;
    SharedLockGuard_140B454E0(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_140B454E0() { ReleaseSRWLockShared(pLock); }
};

struct Entry_140B454E0
{
    char pad00[0x44];
    char volatile bFlag;                    // 0x44
};

struct List_140B454E0
{
    char pad00[0x18];
    _RTL_SRWLOCK tLock;                     // 0x18
    char pad20[0x50];
    Entry_140B454E0** ppEntries;            // 0x70
    unsigned int nCount;                    // 0x78
};

// 0x0000000140B454E0
void sub_0000000140B454E0(List_140B454E0* pList)
{
    SharedLockGuard_140B454E0 tGuard(&pList->tLock);
    for (unsigned int i = 0; i < pList->nCount; ++i)
        _InterlockedExchange8(&pList->ppEntries[i]->bFlag, 1);
}
