struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140548360
{
    char unk0x00[0x50];
    void* pData;                            // 0x50
    long long nSize;                        // 0x58
    long long nCapacity;                    // 0x60  negative: the buffer is not owned
    char unk0x68[0x80 - 0x68];
};
void sub_0000000140548360(Element_140548360* pFirst, Element_140548360* pLast);   // 0x0000000140548360
void sub_0000000140174E10(void* pMember);               // 0x0000000140174E10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_14054A590
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_14054A590
{
    Element_140548360* pBegin;             // 0x00
    Element_140548360* pEnd;               // 0x08
    Element_140548360* pCapacity;          // 0x10
};

struct Object_14054A590
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_14054A590 tPlain;        // 0x20
    ItemVector_14054A590 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x000000014054A590
void sub_000000014054A590(Object_14054A590* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_0000000140548360(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_140548360* pStorage = pThis->tItems.pBegin;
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
