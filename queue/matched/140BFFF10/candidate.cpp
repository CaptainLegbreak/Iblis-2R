struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_140BFFF10
{
    Buffer tName;                   // 0x00
    char unk0x18[0x18];
};

struct Array_140BFFF10
{
    Element_140BFFF10* pData;       // 0x00
    unsigned long long nCount;      // 0x08
};

// Frees each 0x30-byte element's owned buffer and empties the array; the storage itself is kept.
// 0x0000000140BFFF10
void sub_0000000140BFFF10(Array_140BFFF10* pArray)
{
    Element_140BFFF10* pElement = pArray->pData;
    Element_140BFFF10* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        FreeBuffer(pElement->tName);
    pArray->nCount = 0;
}
