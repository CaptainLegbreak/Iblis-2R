extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Closes the slot table: under its lock marks it closed, then clears every active slot, or flags a busy one to clear later.
struct _RTL_SRWLOCK_140B5C040 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_140B5C040* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_140B5C040* pLock);

struct ScopedLock_140B5C040
{
    _RTL_SRWLOCK_140B5C040* pLock;

    __forceinline ScopedLock_140B5C040(_RTL_SRWLOCK_140B5C040& t) : pLock(&t) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~ScopedLock_140B5C040() { ReleaseSRWLockExclusive(pLock); }
};

struct Slot_140B5C040
{
    char aUnk00[0x08];
    void* pData;                            // 0x08
    void* pExtra;                           // 0x10
    char aUnk18[0x10];
    unsigned int nSize;                     // 0x28
    bool bActive;                           // 0x2C
    bool bPendingClear;                     // 0x2D
    bool bBusy;                             // 0x2E
    char aUnk2F[0x41];
};

struct Table_140B5C040
{
    char aUnk00[0x08];
    unsigned int nCount;                    // 0x08
    char aUnk0C[0x04];
    _RTL_SRWLOCK_140B5C040 tLock;           // 0x10
    char aUnk18[0x10];
    Slot_140B5C040* pSlots;                 // 0x28
    volatile bool bClosed;                  // 0x30
};

struct Object_140B5C040
{
    char aUnk00[0x38];
    Table_140B5C040* pTable;                // 0x38
};

// 0x0000000140B5C040
void sub_0000000140B5C040(Object_140B5C040* pObject)
{
    Table_140B5C040* pTable = pObject->pTable;
    if (!pTable || pTable->bClosed)
        return;
    ScopedLock_140B5C040 tGuard(pTable->tLock);
    pTable->bClosed = true;
    _ReadWriteBarrier();
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        Slot_140B5C040* pSlot = &pTable->pSlots[i];
        if (!pSlot->bActive)
            continue;
        if (pSlot->bBusy)
        {
            pSlot->bPendingClear = true;
        }
        else
        {
            pSlot->pData = 0;
            pSlot->pExtra = 0;
            pSlot->nSize = 0;
            pSlot->bActive = false;
        }
    }
}

