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
struct Buffer_140651A90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140651A90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_0000000140548190(void* pFirst, void* pLast);   // 0x0000000140548190
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// A 0x10-byte element.
struct Element40548190_140651A90
{
    unsigned char abBytes[0x10];
};

// An array: destroys its elements, then frees the storage unless the capacity is negative (borrowed storage), and
// forgets the pointer.
struct Array40548190_140651A90
{
    Element40548190_140651A90* pData;   // 0x00
    long long nSize;              // 0x08
    long long nCapacity;          // 0x10

    ~Array40548190_140651A90()
    {
        sub_0000000140548190(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// One element.
struct Element_140651A90
{
    Buffer_140651A90 tBuffer00;   // 0x0
    char aPad18[0x20];
    Array40548190_140651A90 tArray38;   // 0x38
    char aPad50[0x48];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000140651A90
void sub_0000000140651A90(Element_140651A90* pFirst, Element_140651A90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140651A90();
    }
}
