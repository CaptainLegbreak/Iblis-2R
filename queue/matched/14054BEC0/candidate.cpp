struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct String_000000014054BEC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_000000014054BEC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_000000014054BEC0
{
    String_000000014054BEC0 name;           // 0x00
    char pad0x18[0x58 - 0x18];
};

struct Vector_000000014054BEC0
{
    Element_000000014054BEC0* pFirst;       // 0x00
    Element_000000014054BEC0* pLast;        // 0x08
    Element_000000014054BEC0* pEnd;         // 0x10

    void Tidy();
};

inline void DestroyRange_000000014054BEC0(Element_000000014054BEC0* pFirst, Element_000000014054BEC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_000000014054BEC0();
}

// Destroys every element, frees the storage and empties the vector.
// 0x000000014054BEC0
void Vector_000000014054BEC0::Tidy()
{
    if (pFirst)
    {
        DestroyRange_000000014054BEC0(pFirst, pLast);
        Element_000000014054BEC0* pStorage = pFirst;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pFirst = nullptr;
        pLast = nullptr;
        pEnd = nullptr;
    }
}
