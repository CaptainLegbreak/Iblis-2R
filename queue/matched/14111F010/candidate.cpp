struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IOwned14111F010
{
    virtual void Destroy(int nFlags);
};
struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;

    IOwned14111F010* Get()
    {
        return (*(unsigned char*)&nTagged & 1) ? (IOwned14111F010*)(nTagged & ~1ull) : (IOwned14111F010*)this;
    }
};
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Object14111F010
{
    sub_0000000140069E80_Slot tSlot;
    char _unk0x08[0x20];
    char tList[0x18];
    char* pBuffer;
    char _unk0x48[0x8];
    long long nCapacity;
};

// Destructor: frees an owned buffer, tears down the list, then destroys the slot's object.
// 0x000000014111F010
void sub_000000014111F010(Object14111F010* pObject)
{
    if (pObject->nCapacity >= 0)
    {
        char* pBuffer = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
    sub_0000000140724520((Array_140724520*)pObject->tList);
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
    sub_000000014005F1C0(&pObject->tSlot);
}
