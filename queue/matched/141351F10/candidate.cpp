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
struct Element_141351F10
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x10];

    ~Element_141351F10()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_141351F10
{
    Element_141351F10* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases the range: moves the later elements down, destroys the left-over tail and shrinks the size.
// 0x0000000141351F10
Element_141351F10* sub_0000000141351F10(Vector_141351F10* pThis, Element_141351F10* pFirst, Element_141351F10* pLast)
{
    if (pFirst == pLast)
        return pLast;
    Element_141351F10* pDst = pFirst;
    Element_141351F10* pEnd = pThis->pData + pThis->nSize;
    for (Element_141351F10* pSrc = pLast; pSrc != pEnd; ++pDst, ++pSrc)
        ((String_140088E90*)(pDst))->MoveFrom(*(String_140088E90*)(pSrc));
    pEnd = pThis->pData + pThis->nSize;
    for (Element_141351F10* p = pDst; p != pEnd; ++p)
        p->~Element_141351F10();
    pThis->nSize = pDst - pThis->pData;
    return pFirst;
}
