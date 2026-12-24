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
struct Buffer_1412F4300
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1412F4300()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// One element: 3 buffers among plain fields.
struct Element_1412F4300
{
    char aPad00[0x8];
    Buffer_1412F4300 tBuffer08;   // 0x8
    char aPad20[0x20];
    Buffer_1412F4300 tBuffer40;   // 0x40
    char aPad58[0x18];
    Buffer_1412F4300 tBuffer70;   // 0x70
    char aPad88[0x18];
};

// Destroys every element in [pFirst, pLast).
// 0x00000001412F4300
void sub_00000001412F4300(Element_1412F4300* pFirst, Element_1412F4300* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1412F4300();
    }
}

