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

struct String_000000014059C930
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_000000014059C930()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_000000014059C930
{
    String_000000014059C930 name;           // 0x00
    char pad0x18[0x70 - 0x18];
};

struct Vector_000000014059C930
{
    Element_000000014059C930* pFirst;       // 0x00
    Element_000000014059C930* pLast;        // 0x08
    Element_000000014059C930* pEnd;         // 0x10

    void Tidy();
};

inline void DestroyRange_000000014059C930(Element_000000014059C930* pFirst, Element_000000014059C930* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_000000014059C930();
}

// Destroys every element, frees the storage and empties the vector.
// 0x000000014059C930
void Vector_000000014059C930::Tidy()
{
    if (pFirst)
    {
        DestroyRange_000000014059C930(pFirst, pLast);
        Element_000000014059C930* pStorage = pFirst;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pFirst = nullptr;
        pLast = nullptr;
        pEnd = nullptr;
    }
}
