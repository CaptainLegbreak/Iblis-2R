struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IOwned1407C2850
{
    virtual void Destroy(int nFlags);
};
struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;

    IOwned1407C2850* Get()
    {
        return (*(unsigned char*)&nTagged & 1) ? (IOwned1407C2850*)(nTagged & ~1ull) : (IOwned1407C2850*)this;
    }
};
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
struct Object_1407C28C0;
void sub_00000001407C28C0(Object_1407C28C0* pThis);   // 0x00000001407C28C0
struct Object1407C2850
{
    sub_0000000140069E80_Slot tSlot;
    char _unk0x08[0x20];
    char* pBuffer;
    char _unk0x30[0x8];
    long long nCapacity;
    char _unk0x40[0x18];
    char tTail[0x8];
};

// Destructor: tears down the tail, frees an owned buffer, then destroys the slot's object.
// 0x00000001407C2850
void sub_00000001407C2850(Object1407C2850* pObject)
{
    sub_00000001407C28C0((Object_1407C28C0*)pObject->tTail);
    if (pObject->nCapacity >= 0)
    {
        char* pBuffer = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
    IOwned1407C2850* pOwned;
    if (*(unsigned char*)&pObject->tSlot.nTagged & 1)
    {
        pOwned = (IOwned1407C2850*)(pObject->tSlot.nTagged & ~1ull);
        if (pOwned)
        {
            goto Destroy;
        }
        return;
    }
    pOwned = (IOwned1407C2850*)&pObject->tSlot;
Destroy:
    pOwned->Destroy(0);
    sub_000000014005F1C0(&pObject->tSlot);
}
