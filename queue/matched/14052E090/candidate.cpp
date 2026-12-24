struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_1405091B0
{
    char a[0x20];
};
void sub_00000001404D6EC0(Element_1405091B0* pElement);   // 0x00000001404D6EC0
struct Vector_14052E090
{
    Element_1405091B0* pBegin;   // 0x00
    Element_1405091B0* pEnd;   // 0x08
    Element_1405091B0* pCapacity;   // 0x10
};
inline void DestroyRange_14052E090(Element_1405091B0* pFirst, Element_1405091B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001404D6EC0(pFirst);
}

// Releases a vector of 0x20-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014052E090
void sub_000000014052E090(Vector_14052E090* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052E090(pVector->pBegin, pVector->pEnd);
        Element_1405091B0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
