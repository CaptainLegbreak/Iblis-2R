struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_1405AF7A0
{
    char aData[0x100];
};
void sub_00000001405B0880(Element_1405AF7A0* pElement);   // 0x00000001405B0880

struct Vector_1405AF7A0
{
    Element_1405AF7A0* pBegin;              // 0x00
    Element_1405AF7A0* pEnd;                // 0x08
    Element_1405AF7A0* pCapacity;           // 0x10
};

inline void DestroyRange_1405AF7A0(Element_1405AF7A0* pFirst, Element_1405AF7A0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405B0880(pFirst);
}

// Releases a vector of 0x100-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001405AF7A0
void sub_00000001405AF7A0(Vector_1405AF7A0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405AF7A0(pVector->pBegin, pVector->pEnd);
        Element_1405AF7A0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
