// 0x0000000140843F40  lane 2r-djd1
// Destroys a growable array of owning pointers (each non-null one is released through sub_000000014094EC60),
// then frees the storage unless the array does not own it.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014094EC60(void* pOwned);   // 0x000000014094EC60
// iblis: differs releases the object passed in rcx; the tree also declares it with no parameters

struct Owner_140843F40
{
    void* pOwned;

    ~Owner_140843F40()
    {
        if (pOwned)
            sub_000000014094EC60(pOwned);
    }
};

// The top bit of the capacity word marks storage the array does not own.
struct Array_140843F40
{
    Owner_140843F40* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843F40();
};

// 0x0000000140843F40
Array_140843F40::~Array_140843F40()
{
    Owner_140843F40* pEnd = pData + nCount;
    for (Owner_140843F40* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Owner_140843F40();
    if (!bNotOwned)
    {
        void* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = nullptr;
    }
}
