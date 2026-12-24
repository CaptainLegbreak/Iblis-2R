struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140171D20
{
    char aData[0x250];
};
void sub_0000000140172750(Element_140171D20* pElement);   // 0x0000000140172750

struct Vector_140174C20
{
    Element_140171D20* pBegin;              // 0x00
    Element_140171D20* pEnd;                // 0x08
    Element_140171D20* pCapacity;           // 0x10
};

inline void DestroyRange_140174C20(Element_140171D20* pFirst, Element_140171D20* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140172750(pFirst);
}

// Releases a vector of 0x250-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x0000000140174C20
void sub_0000000140174C20(Vector_140174C20* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140174C20(pVector->pBegin, pVector->pEnd);
        Element_140171D20* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
