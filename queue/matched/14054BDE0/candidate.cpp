struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_1405302A0
{
    char a[0x30];
};
void sub_0000000140534AE0(Element_1405302A0* pElement);   // 0x0000000140534AE0
struct Vector_14054BDE0
{
    Element_1405302A0* pBegin;   // 0x00
    Element_1405302A0* pEnd;   // 0x08
    Element_1405302A0* pCapacity;   // 0x10
};
inline void DestroyRange_14054BDE0(Element_1405302A0* pFirst, Element_1405302A0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140534AE0(pFirst);
}

// Releases a vector of 0x30-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014054BDE0
void sub_000000014054BDE0(Vector_14054BDE0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054BDE0(pVector->pBegin, pVector->pEnd);
        Element_1405302A0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
