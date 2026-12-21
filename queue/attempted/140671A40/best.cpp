struct Inner_1405A26B0;
void Payload_1402A5F60(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a small inline buffer; its heap storage goes back to the engine allocator unless the capacity is
// negative.
struct String_140671A40
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140671A40& operator=(String_140671A40& tRight)
    {
        Payload_1402A5F60(reinterpret_cast<Inner_1405A26B0*>(this), reinterpret_cast<Inner_1405A26B0*>(&tRight));
        return *this;
    }
    ~String_140671A40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_140671A40
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_140671A40 tName;                 // 0x10
    long long n38;                          // 0x38
};

struct Array_140671A40
{
    Element_140671A40* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Element_140671A40* sub_0000000140671A40(Element_140671A40* pWhere);
};

// Erases the element at pWhere: shifts the later ones down by assignment, destroys the leftover tail and drops the
// count; returns pWhere.
// 0x0000000140671A40
Element_140671A40* Array_140671A40::sub_0000000140671A40(Element_140671A40* pWhere)
{
    Element_140671A40* pDest = pWhere;
    Element_140671A40* pEnd = pData + nCount;
    for (Element_140671A40* pSource = pWhere + 1; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    Element_140671A40* pLast = pData + nCount;
    for (; pDest != pLast; ++pDest)
        pDest->~Element_140671A40();
    --nCount;
    return pWhere;
}
