struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405971E0
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x58];
};
void sub_00000001405971E0(Element_1405971E0* pFirst, Element_1405971E0* pLast);   // 0x00000001405971E0
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140598E80
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_140598E80
{
    Element_1405971E0* pBegin;             // 0x00
    Element_1405971E0* pEnd;               // 0x08
    Element_1405971E0* pCapacity;          // 0x10
};

struct Object_140598E80
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_140598E80 tPlain;        // 0x20
    ItemVector_140598E80 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x0000000140598E80
void sub_0000000140598E80(Object_140598E80* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405971E0(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_1405971E0* pStorage = pThis->tItems.pBegin;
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
