struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Entry1405972F0
{
    char* pData;
    char _unk0x08[0x8];
    long long nCapacity;
    char _unk0x18[0xA0];
    char Tail[0x20];
};
void sub_00000001405972F0(Entry1405972F0* pFirst, Entry1405972F0* pLast);   // 0x00000001405972F0
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_1405B7600
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_1405B7600
{
    Entry1405972F0* pBegin;             // 0x00
    Entry1405972F0* pEnd;               // 0x08
    Entry1405972F0* pCapacity;          // 0x10
};

struct Object_1405B7600
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_1405B7600 tPlain;        // 0x20
    ItemVector_1405B7600 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x00000001405B7600
void sub_00000001405B7600(Object_1405B7600* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405972F0(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Entry1405972F0* pStorage = pThis->tItems.pBegin;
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
