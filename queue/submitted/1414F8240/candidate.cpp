// 0x00000001414F8240  lane 2r-djd1
// Destroys a growable array of 0x18-byte elements, then frees its storage unless the array does not own it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1414F8240
{
    char aData[0x18];

    ~Element_1414F8240();   // 0x0000000140235B10
};

// The top bit of the capacity word marks storage the array does not own.
struct Array_1414F8240
{
    Element_1414F8240* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1414F8240();
};

// 0x00000001414F8240
Array_1414F8240::~Array_1414F8240()
{
    Element_1414F8240* pEnd = pData + nCount;
    for (Element_1414F8240* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Element_1414F8240();
    if (!bNotOwned)
    {
        void* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = nullptr;
    }
}
