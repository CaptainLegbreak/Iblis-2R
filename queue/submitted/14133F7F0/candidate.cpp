struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A 0x28-byte element: an owned buffer (capacity negative when not owned) and two more words.
struct Element_14133F7F0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x10];

    ~Element_14133F7F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_14133F7F0
{
    Element_14133F7F0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases the element: moves the later ones down one place, destroys the last and shrinks the size.
// 0x000000014133F7F0
Element_14133F7F0* sub_000000014133F7F0(Vector_14133F7F0* pThis, Element_14133F7F0* pWhere)
{
    Element_14133F7F0* pDst = pWhere;
    Element_14133F7F0* pEnd = pThis->pData + pThis->nSize;
    for (Element_14133F7F0* pSrc = pWhere + 1; pSrc != pEnd; ++pDst, ++pSrc)
        ((String_140088E90*)(pDst))->MoveFrom(*(String_140088E90*)(pSrc));
    pEnd = pThis->pData + pThis->nSize;
    for (; pDst != pEnd; ++pDst)
        pDst->~Element_14133F7F0();
    --pThis->nSize;
    return pWhere;
}
