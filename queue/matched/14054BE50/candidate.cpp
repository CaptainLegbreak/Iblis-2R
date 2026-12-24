struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140530A40
{
    char a[0x30];
};
void sub_0000000140533C80(Element_140530A40* pElement);   // 0x0000000140533C80
struct Vector_14054BE50
{
    Element_140530A40* pBegin;   // 0x00
    Element_140530A40* pEnd;   // 0x08
    Element_140530A40* pCapacity;   // 0x10
};
inline void DestroyRange_14054BE50(Element_140530A40* pFirst, Element_140530A40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140533C80(pFirst);
}

// Releases a vector of 0x30-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014054BE50
void sub_000000014054BE50(Vector_14054BE50* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054BE50(pVector->pBegin, pVector->pEnd);
        Element_140530A40* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
