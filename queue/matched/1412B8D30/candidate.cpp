struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A 0x28-byte element: an owned buffer (capacity negative when not owned) and two more words.
struct Element_1412B8D30
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x10];

    ~Element_1412B8D30()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_1412B8D30
{
    Element_1412B8D30* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases the element: moves the later ones down one place, destroys the last and shrinks the size.
// 0x00000001412B8D30
Element_1412B8D30* sub_00000001412B8D30(Vector_1412B8D30* pThis, Element_1412B8D30* pWhere)
{
    Element_1412B8D30* pDst = pWhere;
    Element_1412B8D30* pEnd = pThis->pData + pThis->nSize;
    for (Element_1412B8D30* pSrc = pWhere + 1; pSrc != pEnd; ++pDst, ++pSrc)
        ((String_14007A040*)(pDst))->MoveFrom(*(String_14007A040*)(pSrc));
    pEnd = pThis->pData + pThis->nSize;
    for (; pDst != pEnd; ++pDst)
        pDst->~Element_1412B8D30();
    --pThis->nSize;
    return pWhere;
}
