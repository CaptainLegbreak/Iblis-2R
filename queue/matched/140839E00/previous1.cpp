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
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// A string with a 16-byte inline buffer; a negative capacity marks storage it doesn't own.
struct String_140839E00
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aInline[0x10];         // 0x18

    ~String_140839E00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_140839E00
{
    String_140839E00 tName;     // 0x00
    char aRest[0xC0 - 0x28];    // 0x28
};

struct Vector_140839E00
{
    Element_140839E00* pBegin;  // 0x00
    Element_140839E00* pEnd;    // 0x08
    Element_140839E00* pLimit;  // 0x10

    void Adopt(Element_140839E00* pData, unsigned long long nSize, unsigned long long nCapacity);
};

// Destroys the current elements and frees their block, then takes over the given block.
// 0x0000000140839E00
void Vector_140839E00::Adopt(Element_140839E00* pData, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140839E00* pFirst = pBegin;
    if (pFirst)
    {
        Element_140839E00* pLast = pEnd;
        for (; pFirst != pLast; ++pFirst)
            pFirst->~Element_140839E00();
        Element_140839E00* pBlock = pBegin;
        if (pBlock)
            sub_00000001406DC3E0()->Free(pBlock);
    }
    pBegin = pData;
    pEnd = pData + nSize;
    pLimit = pData + nCapacity;
}
