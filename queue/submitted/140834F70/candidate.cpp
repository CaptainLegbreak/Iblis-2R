struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Buffer_140834E10
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Element_140834E10
{
    char _unk0x00[0x8];
    Buffer_140834E10 tBuffer;   // 0x08
    char _unk0x20[0xA0];
};
void sub_0000000140834E10(Element_140834E10* pFirst, Element_140834E10* pLast);   // 0x0000000140834E10
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140834F70
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_140834F70
{
    Element_140834E10* pBegin;             // 0x00
    Element_140834E10* pEnd;               // 0x08
    Element_140834E10* pCapacity;          // 0x10
};

struct Object_140834F70
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_140834F70 tPlain;        // 0x20
    ItemVector_140834F70 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x0000000140834F70
void sub_0000000140834F70(Object_140834F70* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_0000000140834E10(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_140834E10* pStorage = pThis->tItems.pBegin;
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
