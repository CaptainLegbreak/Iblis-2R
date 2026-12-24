struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IOwned14111F010
{
    virtual void Destroy(int nFlags);
};
struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;

    IOwned14111F010* Get()
    {
        return (*(unsigned char*)&nTagged & 1) ? (IOwned14111F010*)(nTagged & ~1ull) : (IOwned14111F010*)this;
    }
};
void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Object14109A8E0
{
    sub_0000000140064930_Slot tSlot;
    char _unk0x08[0x20];
    char tList[0x18];
    char* pBuffer;
    char _unk0x48[0x8];
    long long nCapacity;
};

// Destructor: frees an owned buffer, tears down the list, then destroys the slot's object.
// 0x000000014109A8E0
void sub_000000014109A8E0(Object14109A8E0* pObject)
{
    if (pObject->nCapacity >= 0)
    {
        char* pBuffer = pObject->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
    }
    sub_00000001406B4820((Array_1406B4820*)pObject->tList);
    IOwned14111F010* pOwned;
    if (*(unsigned char*)&pObject->tSlot.nTagged & 1)
    {
        pOwned = (IOwned14111F010*)(pObject->tSlot.nTagged & ~1ull);
        if (pOwned)
        {
            goto Destroy;
        }
        return;
    }
    pOwned = (IOwned14111F010*)&pObject->tSlot;
Destroy:
    pOwned->Destroy(0);
    sub_000000014005EF70(&pObject->tSlot);
}
