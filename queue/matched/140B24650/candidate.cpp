struct _RTL_SRW0x128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW0x128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW0x128* pLock);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Item_140B24650
{
    virtual void Reset(int nMode);
};

struct Queue_140B24650
{
    unsigned char aList[0x128 - 0x90];  // 0x00
    _RTL_SRW0x128 tLock;                // 0x98

    __forceinline void Add(Item_140B24650* pItem)
    {
        AcquireSRWLockExclusive(&tLock);
        sub_0000000140BC8180(aList, reinterpret_cast<char*>(pItem));
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Owner_140B24650
{
    unsigned char aUnknown00[0x90];
    Queue_140B24650 tQueue;             // 0x90
};

// Resets the item, then adds it to the owner's list under the lock.
// 0x0000000140B24650
void sub_0000000140B24650(Owner_140B24650* pOwner, Item_140B24650* pItem)
{
    pItem->Reset(0);
    pOwner->tQueue.Add(pItem);
}
