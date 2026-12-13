struct _RTL_SRWLOCK { void* Ptr; };
// The import slots 0x1415DCA00/0x1415DCA08 are AcquireSRWLockShared/ReleaseSRWLockShared: they sit just before the
// exclusive pair at 0x1415DCA10/0x1415DCA18, always come as an acquire/release pair around reads of the data next to
// an 8-byte lock (0x1400B55D3 reads a string's pointer and size under it), and the same lock fields (+0xD0 in the
// 0x140B4xxxx objects) are taken with the exclusive pair where the code writes.
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct SharedLockGuard_140B45470
{
    _RTL_SRWLOCK* pLock;
    SharedLockGuard_140B45470(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_140B45470() { ReleaseSRWLockShared(pLock); }
};

struct Entry_140B45470
{
    char pad00[0x10];
    void* pKey;                             // 0x10
    char pad18[0x2C];
    char volatile bFlag;                    // 0x44
};

struct List_140B45470
{
    char pad00[0x18];
    _RTL_SRWLOCK tLock;                     // 0x18
    char pad20[0x50];
    Entry_140B45470** ppEntries;            // 0x70
    unsigned int nCount;                    // 0x78
};

// Sets the flag of the entry whose key is pKey, under the list's shared lock (the sibling of 0x140B454E0, which
// sets every entry's flag).
// 0x0000000140B45470
void sub_0000000140B45470(List_140B45470* pList, void* pKey)
{
    SharedLockGuard_140B45470 tGuard(&pList->tLock);
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        Entry_140B45470* pEntry = pList->ppEntries[i];
        if (pEntry->pKey == pKey)
        {
            _InterlockedExchange8(&pEntry->bFlag, 1);
            break;
        }
    }
}
