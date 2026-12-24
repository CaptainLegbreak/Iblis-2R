struct Inner_140533D80;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a small inline buffer; its heap storage goes back to the engine allocator unless the capacity is
// negative.
struct String_140602190
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140602190& operator=(String_140602190& tRight)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(*reinterpret_cast<String_14007A040*>(&tRight));
        return *this;
    }
    ~String_140602190()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_140602190
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_140602190 tName;                 // 0x10
    long long n38;                          // 0x38
};

struct Array_140602190
{
    Element_140602190* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Element_140602190* sub_0000000140602190(Element_140602190* pWhere);
};

// Erases the element at pWhere: shifts the later ones down by assignment, destroys the leftover tail and drops the
// count; returns pWhere.
// 0x0000000140602190
Element_140602190* Array_140602190::sub_0000000140602190(Element_140602190* pWhere)
{
    Element_140602190* pDest = pWhere;
    Element_140602190* pEnd = pData + nCount;
    for (Element_140602190* pSource = pWhere + 1; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    Element_140602190* pLast = pData + nCount;
    for (; pDest != pLast; ++pDest)
        pDest->~Element_140602190();
    --nCount;
    return pWhere;
}
