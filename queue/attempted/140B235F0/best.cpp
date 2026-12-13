struct _RTL_SRW0x120 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW0x120* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW0x120* pLock);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Item_140B235F0
{
    virtual void Reset(int nMode);
};

struct Owner_140B235F0
{
    unsigned char aUnknown00[0x88];
    unsigned char aList[0x120 - 0x88];   // 0x88
    _RTL_SRW0x120 tLock;                // 0x120
};

// Resets the item, then adds it to the owner's list under the lock.
// 0x0000000140B235F0
void sub_0000000140B235F0(Owner_140B235F0* pOwner, Item_140B235F0* pItem)
{
    pItem->Reset(0);
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140BC8180(pOwner->aList, reinterpret_cast<char*>(pItem));
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
