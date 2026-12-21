struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Object_1405B6F60
{
    void* pData;                    // 0x00
    char aUnk08[0x8];
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char aUnk18[0xC0 - 0x18];
    void* pHandle;                  // 0xC0
};
void sub_00000001405B6F60(Object_1405B6F60* pFirst, Object_1405B6F60* pLast);   // 0x00000001405B6F60
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_1405B85C0
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_1405B85C0
{
    Object_1405B6F60* pBegin;             // 0x00
    Object_1405B6F60* pEnd;               // 0x08
    Object_1405B6F60* pCapacity;          // 0x10
};

struct Object_1405B85C0
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_1405B85C0 tPlain;        // 0x20
    ItemVector_1405B85C0 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x00000001405B85C0
void sub_00000001405B85C0(Object_1405B85C0* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001405B6F60(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Object_1405B6F60* pStorage = pThis->tItems.pBegin;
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
