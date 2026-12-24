struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140532320
{
    char a[0x418];
};
void sub_0000000140534B50(Element_140532320* pElement);   // 0x0000000140534B50
struct Vector_14054C0C0
{
    Element_140532320* pBegin;   // 0x00
    Element_140532320* pEnd;   // 0x08
    Element_140532320* pCapacity;   // 0x10
};
inline void DestroyRange_14054C0C0(Element_140532320* pFirst, Element_140532320* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140534B50(pFirst);
}

// Releases a vector of 0x418-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014054C0C0
void sub_000000014054C0C0(Vector_14054C0C0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054C0C0(pVector->pBegin, pVector->pEnd);
        Element_140532320* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
