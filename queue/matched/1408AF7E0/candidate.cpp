struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1408AE330
{
    ~Array_1408AE330();   // 0x00000001408AE330
};

struct Element_1408AF7E0
{
    void* p0;                               // 0x00
    char member8[0x40 - 0x08];              // 0x08, destroyed by 0x1408AE330
};

struct Array_1408AF7E0
{
    Element_1408AF7E0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

// Destroys every element's member at +8, then frees the buffer when the array owns it and clears the pointer.
// 0x00000001408AF7E0
void sub_00000001408AF7E0(Array_1408AF7E0* pArray)
{
    Element_1408AF7E0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1408AF7E0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        ((Array_1408AE330*)(pElement->member8))->~Array_1408AE330();

    if (!(pArray->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
