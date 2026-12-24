struct _RTL_SRW0x128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW0x128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW0x128* pLock);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Item_140AAA730
{
    virtual void Reset(int nMode);
};

struct Queue_140AAA730
{
    unsigned char aList[0x128 - 0x90];  // 0x00
    _RTL_SRW0x128 tLock;                // 0x98

    __forceinline void Add(Item_140AAA730* pItem)
    {
        AcquireSRWLockExclusive(&tLock);
        sub_0000000140B4DDE0(aList, reinterpret_cast<char*>(pItem));
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Owner_140AAA730
{
    unsigned char aUnknown00[0x90];
    Queue_140AAA730 tQueue;             // 0x90
};

// Resets the item, then adds it to the owner's list under the lock.
// 0x0000000140AAA730
void sub_0000000140AAA730(Owner_140AAA730* pOwner, Item_140AAA730* pItem)
{
    pItem->Reset(0);
    pOwner->tQueue.Add(pItem);
}
