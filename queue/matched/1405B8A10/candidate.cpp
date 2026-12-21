struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Record_1405B6EA0
{
    char pad0[0x28];
    void* pData;               // +0x28
    unsigned long long nSize;
    long long nCapacity;       // negative when the buffer is borrowed
    char padEnd[0xE0 - 0x28 - 0x18];
};
void sub_00000001405B6EA0(Record_1405B6EA0* pFirst, Record_1405B6EA0* pLast);   // 0x00000001405B6EA0
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_1405B8A10
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_1405B8A10
{
    Record_1405B6EA0* pBegin;             // 0x00
    Record_1405B6EA0* pEnd;               // 0x08
    Record_1405B6EA0* pCapacity;          // 0x10
};

struct Object_1405B8A10
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_1405B8A10 tPlain;        // 0x20
    ItemVector_1405B8A10 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x00000001405B8A10
void sub_00000001405B8A10(Object_1405B8A10* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405B6EA0(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Record_1405B6EA0* pStorage = pThis->tItems.pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pThis->tItems.pBegin = 0;
        pThis->tItems.pEnd = 0;
        pThis->tItems.pCapacity = 0;
    }
    char* pStorage = pThis->tPlain.pBegin;
    if (pStorage)
    {
        sub_00000001406DC3E0()->Free(pStorage);
        pThis->tPlain.pBegin = 0;
        pThis->tPlain.pEnd = 0;
        pThis->tPlain.pCapacity = 0;
    }
    sub_00000001401B2760(pThis->aMember);
}
