// 0x0000000140C8C170  lane 2r-djd1
// Destroys a growable array of 0x48-byte elements, then frees its storage unless the array does not own it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C8C170
{
    char aData[0x48];

    ~Element_140C8C170();   // 0x000000014072BD90
};

// The top bit of the capacity word marks storage the array does not own.
struct Array_140C8C170
{
    Element_140C8C170* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140C8C170();
};

// 0x0000000140C8C170
Array_140C8C170::~Array_140C8C170()
{
    Element_140C8C170* pEnd = pData + nCount;
    for (Element_140C8C170* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Element_140C8C170();
    if (!bNotOwned)
    {
        void* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = nullptr;
    }
}
