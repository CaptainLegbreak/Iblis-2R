// 0x00000001407D2DD0  lane 2r-djd1
// Destroys a growable array of owning pointers (each non-null one is released through Release),
// then frees the storage unless the array does not own it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void Release(void* pOwned);   // 0x00000001408DD330
// iblis: differs releases the object passed in rcx; the tree also declares it with no parameters

struct Owner_1407D2DD0
{
    void* pOwned;

    ~Owner_1407D2DD0()
    {
        if (pOwned)
            Release(pOwned);
    }
};

// The top bit of the capacity word marks storage the array does not own.
struct Array_1407D2DD0
{
    Owner_1407D2DD0* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1407D2DD0();
};

// 0x00000001407D2DD0
Array_1407D2DD0::~Array_1407D2DD0()
{
    Owner_1407D2DD0* pEnd = pData + nCount;
    for (Owner_1407D2DD0* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Owner_1407D2DD0();
    if (!bNotOwned)
    {
        void* pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
        pData = nullptr;
    }
}
