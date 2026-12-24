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
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

// A string with a 16-byte inline buffer; a negative capacity marks storage it doesn't own.
struct String_1407C8C40
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aInline[0x10];         // 0x18

    ~String_1407C8C40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_1407C8C40
{
    String_1407C8C40 tName;     // 0x00
    char aRest[0xC0 - 0x28];    // 0x28
};

struct Vector_1407C8C40
{
    Element_1407C8C40* pBegin;  // 0x00
    Element_1407C8C40* pEnd;    // 0x08
    Element_1407C8C40* pLimit;  // 0x10

    void Adopt(Element_1407C8C40* pData, unsigned long long nSize, unsigned long long nCapacity);
};

// Destroys the current elements and frees their block, then takes over the given block.
// 0x00000001407C8C40
void Vector_1407C8C40::Adopt(Element_1407C8C40* pData, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1407C8C40* pFirst = pBegin;
    if (pFirst)
    {
        Element_1407C8C40* pLast = pEnd;
        for (; pFirst != pLast; ++pFirst)
            pFirst->~Element_1407C8C40();
        Element_1407C8C40* pBlock = pBegin;
        if (pBlock)
            sub_000000014066C7B0()->Free(pBlock);
    }
    pBegin = pData;
    pEnd = pData + nSize;
    pLimit = pData + nCapacity;
}
