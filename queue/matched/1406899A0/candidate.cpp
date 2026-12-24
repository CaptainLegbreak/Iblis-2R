struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140685E70 { char _unk0x00[0x20]; };
void sub_00000001406863A0(Element_140685E70* pElement);   // 0x00000001406863A0

struct Vector_1406899A0
{
    Element_140685E70* pBegin;              // 0x00
    Element_140685E70* pEnd;                // 0x08
    Element_140685E70* pCapacity;           // 0x10
};

inline void DestroyRange_1406899A0(Element_140685E70* pFirst, Element_140685E70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406863A0(pFirst);
}

// Releases a vector of 0x20-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001406899A0
void sub_00000001406899A0(Vector_1406899A0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1406899A0(pVector->pBegin, pVector->pEnd);
        Element_140685E70* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
