struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_1408BF8D0
{
    Buffer tFirst;                          // 0x00
    unsigned char pad18[0xB8 - 0x18];
    Buffer tSecond;                         // 0xB8
    unsigned char padD0[0x170 - 0xD0];
};
void sub_00000001408BF8D0(Element_1408BF8D0* pFirst, Element_1408BF8D0* pLast);   // 0x00000001408BF8D0
void sub_00000001401B2760(void* pMember);               // 0x00000001401B2760
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_1408C0190
{
    char* pBegin;                   // 0x00
    char* pEnd;                     // 0x08
    char* pCapacity;                // 0x10
};

struct ItemVector_1408C0190
{
    Element_1408BF8D0* pBegin;             // 0x00
    Element_1408BF8D0* pEnd;               // 0x08
    Element_1408BF8D0* pCapacity;          // 0x10
};

struct Object_1408C0190
{
    char unk0x00[8];
    char aMember[0x18];             // 0x08
    Vector_1408C0190 tPlain;        // 0x20
    ItemVector_1408C0190 tItems;        // 0x38
};

// Tears down the object: destroys and frees the item vector at +0x38, frees the plain vector at +0x20, then
// releases the member at +0x08.
// 0x00000001408C0190
void sub_00000001408C0190(Object_1408C0190* pThis)
{
    if (pThis->tItems.pBegin)
    {
        sub_00000001408BF8D0(pThis->tItems.pBegin, pThis->tItems.pEnd);
        Element_1408BF8D0* pStorage = pThis->tItems.pBegin;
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
