struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_14064AA80
{
    void* pData;                  // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10, negative: storage not owned
};

struct Element_14064AA80
{
    Buffer_14064AA80 tBuffer;     // 0x00
    char aUnknown18[0x38];
};

struct Array_14064AA80
{
    Element_14064AA80* pData;     // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10, negative: storage not owned
};

// Frees every element's buffer, then the array's own storage if it owns it.
// 0x000000014064AA80
void sub_000000014064AA80(Array_14064AA80* pArray)
{
    Element_14064AA80* pElement = pArray->pData;
    Element_14064AA80* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
    {
        if (pElement->tBuffer.nCapacity >= 0)
        {
            void* pMemory = pElement->tBuffer.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}
