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
struct Buffer_1405C02D0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405C02D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage); it forgets the pointer once freed.
struct BufferN_1405C02D0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~BufferN_1405C02D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// One element.
struct Element_1405C02D0
{
    char aPad00[0x8];
    Buffer_1405C02D0 tBuffer08;   // 0x8
    char aPad20[0xA8];
    BufferN_1405C02D0 tBufferC8;   // 0xC8
    char aPadE0[0x8];
};

// Destroys every element in [pFirst, pLast).
// 0x00000001405C02D0
void sub_00000001405C02D0(Element_1405C02D0* pFirst, Element_1405C02D0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1405C02D0();
    }
}
