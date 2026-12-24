struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14050F580
{
    ~Element_14050F580();   // 0x000000014050F580
    char a[0xd0];
};
struct Vector_14052F5C0
{
    Element_14050F580* pBegin;   // 0x00
    Element_14050F580* pEnd;   // 0x08
    Element_14050F580* pCapacity;   // 0x10
};
inline void DestroyRange_14052F5C0(Element_14050F580* pFirst, Element_14050F580* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_14050F580();
}

// Releases a vector of 0xd0-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014052F5C0
void sub_000000014052F5C0(Vector_14052F5C0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052F5C0(pVector->pBegin, pVector->pEnd);
        Element_14050F580* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
