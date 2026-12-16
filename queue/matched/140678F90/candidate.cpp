struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140678F90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140678F90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A 0x438-byte element: a buffer, inline storage, and a flag for whether it holds a value.
struct Element_140678F90
{
    unsigned long long nKey;     // 0x00
    Buffer_140678F90 tBuffer;    // 0x08
    char aInline[0x414];         // 0x20
    bool bValid;                 // 0x434

    ~Element_140678F90()
    {
        bValid = false;
    }
};

struct Array_140678F90
{
    Element_140678F90* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element, then frees the storage and forgets it.
// 0x0000000140678F90
void sub_0000000140678F90(Array_140678F90* pArray)
{
    for (Element_140678F90* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_140678F90();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
