struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Object_140548490
{
    void* pData;                    // 0x00
    char aUnk08[0x8];
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char aUnk18[0xC0 - 0x18];
    void* pHandle;                  // 0xC0
};
void sub_0000000140548490(Object_140548490* pFirst, Object_140548490* pLast);   // 0x0000000140548490
void sub_0000000140174E10(void* pMember);               // 0x0000000140174E10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140549AF0
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_140549AF0
{
    Object_140548490* pBegin;             // 0x00
    Object_140548490* pEnd;               // 0x08
    Object_140548490* pCapacity;          // 0x10
};

struct Object_140549AF0
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_140549AF0 tPlain;        // 0x20
    ItemVector_140549AF0 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x0000000140549AF0
void sub_0000000140549AF0(Object_140549AF0* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_0000000140548490(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Object_140548490* pStorage = pThis->tItems.pBegin;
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
