struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405B6E30
{
    char unk0x00[0x50];
    void* pData;                            // 0x50
    long long nSize;                        // 0x58
    long long nCapacity;                    // 0x60  negative: the buffer is not owned
    char unk0x68[0x80 - 0x68];
};
void sub_00000001405B6E30(Element_1405B6E30* pFirst, Element_1405B6E30* pLast);   // 0x00000001405B6E30
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_1405B9060
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_1405B9060
{
    Element_1405B6E30* pBegin;             // 0x00
    Element_1405B6E30* pEnd;               // 0x08
    Element_1405B6E30* pCapacity;          // 0x10
};

struct Object_1405B9060
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_1405B9060 tPlain;        // 0x20
    ItemVector_1405B9060 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x00000001405B9060
void sub_00000001405B9060(Object_1405B9060* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405B6E30(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_1405B6E30* pStorage = pThis->tItems.pBegin;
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
