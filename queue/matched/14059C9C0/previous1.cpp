struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_140577BC0
{
    char a[0x20];
};
void sub_0000000140545710(Element_140577BC0* pElement);   // 0x0000000140545710
struct Vector_14059C9C0
{
    Element_140577BC0* pBegin;   // 0x00
    Element_140577BC0* pEnd;   // 0x08
    Element_140577BC0* pCapacity;   // 0x10
};
inline void DestroyRange_14059C9C0(Element_140577BC0* pFirst, Element_140577BC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140545710(pFirst);
}

// Releases a vector of 0x20-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014059C9C0
void sub_000000014059C9C0(Vector_14059C9C0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C9C0(pVector->pBegin, pVector->pEnd);
        Element_140577BC0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
