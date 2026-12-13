struct _RTL_SRW0x128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW0x128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW0x128* pLock);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Item_140B24650
{
    virtual void Reset(int nMode);
};

struct Owner_140B24650
{
    unsigned char aUnknown00[0x90];
    unsigned char aList[0x128 - 0x90];   // 0x90
    _RTL_SRW0x128 tLock;                // 0x128
};

// Resets the item, then adds it to the owner's list under the lock.
// 0x0000000140B24650
void sub_0000000140B24650(Owner_140B24650* pOwner, Item_140B24650* pItem)
{
    pItem->Reset(0);
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140BC8180(pOwner->aList, reinterpret_cast<char*>(pItem));
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
