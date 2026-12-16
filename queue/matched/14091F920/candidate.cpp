struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_00000001408F7D90(void* pOwned);   // 0x00000001408F7D90
// iblis: differs releases the object passed in rcx; the tree also declares it with no parameters
void sub_000000014094F860(void* pOwned);   // 0x000000014094F860
// iblis: differs releases the object passed in rcx; the tree also declares it with no parameters

struct OwnerA_14091F920
{
    void* pOwned;
    ~OwnerA_14091F920() { if (pOwned) sub_000000014094F860(pOwned); }
};

struct OwnerB_14091F920
{
    void* pOwned;
    ~OwnerB_14091F920() { if (pOwned) sub_00000001408F7D90(pOwned); }
};

struct Element_14091F920
{
    OwnerA_14091F920 tFirst;        // 0x00
    void* p08;                      // 0x08
    OwnerB_14091F920 tSecond;       // 0x10
    void* p18;                      // 0x18
};

struct Array_14091F920
{
    Element_14091F920* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    ~Array_14091F920();
};

// 0x000000014091F920
Array_14091F920::~Array_14091F920()
{
    Element_14091F920* pEnd = pData + nCount;
    for (Element_14091F920* pElement = pData; pElement != pEnd; ++pElement)
        pElement->~Element_14091F920();
    if (nCapacity >= 0)
    {
        void* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = nullptr;
    }
}
