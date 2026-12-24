struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140528A30
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x10];
};
void sub_0000000140528A30(Element_140528A30* pFirst, Element_140528A30* pLast);   // 0x0000000140528A30
void sub_0000000140174E10(void* pMember);               // 0x0000000140174E10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140529EA0
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_140529EA0
{
    Element_140528A30* pBegin;             // 0x00
    Element_140528A30* pEnd;               // 0x08
    Element_140528A30* pCapacity;          // 0x10
};

struct Object_140529EA0
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_140529EA0 tPlain;        // 0x20
    ItemVector_140529EA0 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x0000000140529EA0
void sub_0000000140529EA0(Object_140529EA0* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_0000000140528A30(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_140528A30* pStorage = pThis->tItems.pBegin;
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
