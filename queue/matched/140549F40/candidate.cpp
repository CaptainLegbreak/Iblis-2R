struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Record_1405483D0
{
    char pad0[0x28];
    void* pData;               // +0x28
    unsigned long long nSize;
    long long nCapacity;       // negative when the buffer is borrowed
    char padEnd[0xE0 - 0x28 - 0x18];
};
void sub_00000001405483D0(Record_1405483D0* pFirst, Record_1405483D0* pLast);   // 0x00000001405483D0
void sub_0000000140174E10(void* pMember);               // 0x0000000140174E10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140549F40
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_140549F40
{
    Record_1405483D0* pBegin;             // 0x00
    Record_1405483D0* pEnd;               // 0x08
    Record_1405483D0* pCapacity;          // 0x10
};

struct Object_140549F40
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_140549F40 tPlain;        // 0x20
    ItemVector_140549F40 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x0000000140549F40
void sub_0000000140549F40(Object_140549F40* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405483D0(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Record_1405483D0* pStorage = pThis->tItems.pBegin;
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
