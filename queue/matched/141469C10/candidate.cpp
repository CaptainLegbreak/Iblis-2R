// 0x0000000141469C10  lane 2r-djd1
// Destroys a growable array of 0x18-byte elements, then frees its storage unless the array does not own it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_141469C10
{
    char aData[0x18];

    ~Element_141469C10();   // 0x00000001401F0DC0
};

// The top bit of the capacity word marks storage the array does not own.
struct Array_141469C10
{
    Element_141469C10* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_141469C10();
};

// 0x0000000141469C10
Array_141469C10::~Array_141469C10()
{
    Element_141469C10* pEnd = pData + nCount;
    for (Element_141469C10* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Element_141469C10();
    if (!bNotOwned)
    {
        void* pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
        pData = nullptr;
    }
}
