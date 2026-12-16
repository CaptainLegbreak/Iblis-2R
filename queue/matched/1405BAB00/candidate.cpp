struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct String_00000001405BAB00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_00000001405BAB00()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_00000001405BAB00
{
    String_00000001405BAB00 name;           // 0x00
    char pad0x18[0x60 - 0x18];
};

struct Vector_00000001405BAB00
{
    Element_00000001405BAB00* pFirst;       // 0x00
    Element_00000001405BAB00* pLast;        // 0x08
    Element_00000001405BAB00* pEnd;         // 0x10

    void Tidy();
};

inline void DestroyRange_00000001405BAB00(Element_00000001405BAB00* pFirst, Element_00000001405BAB00* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_00000001405BAB00();
}

// Destroys every element, frees the storage and empties the vector.
// 0x00000001405BAB00
void Vector_00000001405BAB00::Tidy()
{
    if (pFirst)
    {
        DestroyRange_00000001405BAB00(pFirst, pLast);
        Element_00000001405BAB00* pStorage = pFirst;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pFirst = nullptr;
        pLast = nullptr;
        pEnd = nullptr;
    }
}
