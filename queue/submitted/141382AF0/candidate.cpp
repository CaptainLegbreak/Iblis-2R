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
struct Buffer_141382AF0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_141382AF0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// One element: 3 buffers among plain fields.
struct Element_141382AF0
{
    char aPad00[0x8];
    Buffer_141382AF0 tBuffer08;   // 0x8
    char aPad20[0x20];
    Buffer_141382AF0 tBuffer40;   // 0x40
    char aPad58[0x18];
    Buffer_141382AF0 tBuffer70;   // 0x70
    char aPad88[0x18];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000141382AF0
void sub_0000000141382AF0(Element_141382AF0* pFirst, Element_141382AF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_141382AF0();
    }
}

