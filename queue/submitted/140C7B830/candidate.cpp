struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_140C7B830
{
    Buffer tName;                   // 0x00
    char unk0x18[0x18];
};

struct Array_140C7B830
{
    Element_140C7B830* pData;       // 0x00
    unsigned long long nCount;      // 0x08
};

// Frees each 0x30-byte element's owned buffer and empties the array; the storage itself is kept.
// 0x0000000140C7B830
void sub_0000000140C7B830(Array_140C7B830* pArray)
{
    Element_140C7B830* pElement = pArray->pData;
    Element_140C7B830* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        FreeBuffer(pElement->tName);
    pArray->nCount = 0;
}
