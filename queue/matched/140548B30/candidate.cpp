struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Entry1405289C0
{
    char* pData;
    char _unk0x08[0x8];
    long long nCapacity;
    char _unk0x18[0xA0];
    char Tail[0x20];
};
void sub_00000001405289C0(Entry1405289C0* pFirst, Entry1405289C0* pLast);   // 0x00000001405289C0
void sub_0000000140174E10(void* pMember);               // 0x0000000140174E10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140548B30
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_140548B30
{
    Entry1405289C0* pBegin;             // 0x00
    Entry1405289C0* pEnd;               // 0x08
    Entry1405289C0* pCapacity;          // 0x10
};

struct Object_140548B30
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_140548B30 tPlain;        // 0x20
    ItemVector_140548B30 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x0000000140548B30
void sub_0000000140548B30(Object_140548B30* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405289C0(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Entry1405289C0* pStorage = pThis->tItems.pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pThis->tItems.pBegin = 0;
        pThis->tItems.pEnd = 0;
        pThis->tItems.pCapacity = 0;
    }
    char* pStorage = pThis->tPlain.pBegin;
    if (pStorage)
    {
        sub_000000014066C7B0()->Free(pStorage);
        pThis->tPlain.pBegin = 0;
        pThis->tPlain.pEnd = 0;
        pThis->tPlain.pCapacity = 0;
    }
    sub_0000000140174E10(pThis->aMember);
}
