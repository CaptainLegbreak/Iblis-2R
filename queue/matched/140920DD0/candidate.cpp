struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14091F920
{
    ~Array_14091F920();   // 0x000000014091F920
};

struct Element_140920DD0
{
    void* p0;                               // 0x00
    char member8[0x40 - 0x08];              // 0x08, destroyed by 0x14091F920
};

struct Array_140920DD0
{
    Element_140920DD0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

// Destroys every element's member at +8, then frees the buffer when the array owns it and clears the pointer.
// 0x0000000140920DD0
void sub_0000000140920DD0(Array_140920DD0* pArray)
{
    Element_140920DD0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140920DD0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        ((Array_14091F920*)(pElement->member8))->~Array_14091F920();

    if (!(pArray->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
