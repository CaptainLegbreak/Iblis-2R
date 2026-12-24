struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001408869A0(void* pOwned);   // 0x00000001408869A0
// iblis: differs releases the object passed in rcx; the tree also declares it with no parameters
void sub_00000001408DDF30(void* pOwned);   // 0x00000001408DDF30
// iblis: differs releases the object passed in rcx; the tree also declares it with no parameters

struct OwnerA_1408AE330
{
    void* pOwned;
    ~OwnerA_1408AE330() { if (pOwned) sub_00000001408DDF30(pOwned); }
};

struct OwnerB_1408AE330
{
    void* pOwned;
    ~OwnerB_1408AE330() { if (pOwned) sub_00000001408869A0(pOwned); }
};

struct Element_1408AE330
{
    OwnerA_1408AE330 tFirst;        // 0x00
    void* p08;                      // 0x08
    OwnerB_1408AE330 tSecond;       // 0x10
    void* p18;                      // 0x18
};

struct Array_1408AE330
{
    Element_1408AE330* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    ~Array_1408AE330();
};

// 0x00000001408AE330
Array_1408AE330::~Array_1408AE330()
{
    Element_1408AE330* pEnd = pData + nCount;
    for (Element_1408AE330* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Element_1408AE330();
    if (nCapacity >= 0)
    {
        void* pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
        pData = nullptr;
    }
}
