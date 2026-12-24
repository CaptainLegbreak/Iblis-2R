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
struct Buffer_1405E21C0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405E21C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_00000001404D9940(void* pFirst, void* pLast);   // 0x00000001404D9940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// A 0x10-byte element.
struct Element40548190_1405E21C0
{
    unsigned char abBytes[0x10];
};

// An array: destroys its elements, then frees the storage unless the capacity is negative (borrowed storage), and
// forgets the pointer.
struct Array40548190_1405E21C0
{
    Element40548190_1405E21C0* pData;   // 0x00
    long long nSize;              // 0x08
    long long nCapacity;          // 0x10

    ~Array40548190_1405E21C0()
    {
        sub_00000001404D9940(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// One element.
struct Element_1405E21C0
{
    Buffer_1405E21C0 tBuffer00;   // 0x0
    char aPad18[0x20];
    Array40548190_1405E21C0 tArray38;   // 0x38
    char aPad50[0x48];
};

// Destroys every element in [pFirst, pLast).
// 0x00000001405E21C0
void sub_00000001405E21C0(Element_1405E21C0* pFirst, Element_1405E21C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1405E21C0();
    }
}
