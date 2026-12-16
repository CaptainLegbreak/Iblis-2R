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
struct Buffer_14133FAF0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14133FAF0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// One element: 3 buffers among plain fields.
struct Element_14133FAF0
{
    Buffer_14133FAF0 tBuffer00;   // 0x0
    char aPad18[0x18];
    Buffer_14133FAF0 tBuffer30;   // 0x30
    char aPad48[0x18];
    Buffer_14133FAF0 tBuffer60;   // 0x60
    char aPad78[0x10];
};

// Destroys every element in [pFirst, pLast).
// 0x000000014133FAF0
void sub_000000014133FAF0(Element_14133FAF0* pFirst, Element_14133FAF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_14133FAF0();
    }
}

