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
struct Object140B94CE0
{
    sub_0000000140064930_Slot tSlot;
    char _unk0x08[0x20];
    char* pBuffer;                          // 0x28
    char _unk0x30[0x8];
    long long nCapacity;
};

// Destructor: frees an owned buffer, then destroys the slot's object.
// 0x0000000140B94CE0
void sub_0000000140B94CE0(Object140B94CE0* pObject)
{
    if (pObject->nCapacity >= 0)
    {
        char* pBuffer = pObject->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
    }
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
