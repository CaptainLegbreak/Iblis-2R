struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1402C4B40
{
    void* pData;                  // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10, negative: storage not owned
};

struct Element_1402C4B40
{
    Buffer_1402C4B40 tBuffer;     // 0x00
    char aUnknown18[0x18];
};

struct Array_1402C4B40
{
    Element_1402C4B40* pData;     // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10, negative: storage not owned
};

// Frees every element's buffer, then the array's own storage if it owns it.
// 0x00000001402C4B40
void sub_00000001402C4B40(Array_1402C4B40* pArray)
{
    Element_1402C4B40* pElement = pArray->pData;
    Element_1402C4B40* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
    {
        if (pElement->tBuffer.nCapacity >= 0)
        {
            void* pMemory = pElement->tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}
