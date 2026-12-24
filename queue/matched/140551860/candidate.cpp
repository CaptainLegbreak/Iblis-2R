struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140551860
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140551860()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct BufferN_140551860
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~BufferN_140551860()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// One element.
struct Element_140551860
{
    char aPad00[0x8];
    Buffer_140551860 tBuffer08;   // 0x8
    char aPad20[0xA8];
    BufferN_140551860 tBufferC8;   // 0xC8
    char aPadE0[0x8];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000140551860
void sub_0000000140551860(Element_140551860* pFirst, Element_140551860* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140551860();
    }
}
