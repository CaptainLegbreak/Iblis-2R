struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Handle_14063C440
{
    void* pHandle;                  // 0x00
    void* p08;                      // 0x08
    long long nId;                  // 0x10 negative when nothing is held
};

struct Element_14063C440
{
    char pad00[0x18];                // 0x00
    Handle_14063C440 tHandle;     // 0x18
    char pad[0x550 - 0x18 - sizeof(Handle_14063C440)];
};
void sub_000000014063C440(Element_14063C440* pFirst, Element_14063C440* pLast);   // 0x000000014063C440
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_14063C5B0
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_14063C5B0
{
    Element_14063C440* pBegin;             // 0x00
    Element_14063C440* pEnd;               // 0x08
    Element_14063C440* pCapacity;          // 0x10
};

struct Object_14063C5B0
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_14063C5B0 tPlain;        // 0x20
    ItemVector_14063C5B0 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x000000014063C5B0
void sub_000000014063C5B0(Object_14063C5B0* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_000000014063C440(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_14063C440* pStorage = pThis->tItems.pBegin;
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
