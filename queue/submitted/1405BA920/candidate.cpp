struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_14059F370
{
    char a[0x30];
};
void sub_00000001405A25B0(Element_14059F370* pElement);   // 0x00000001405A25B0
struct Vector_1405BA920
{
    Element_14059F370* pBegin;   // 0x00
    Element_14059F370* pEnd;   // 0x08
    Element_14059F370* pCapacity;   // 0x10
};
inline void DestroyRange_1405BA920(Element_14059F370* pFirst, Element_14059F370* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A25B0(pFirst);
}

// Releases a vector of 0x30-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x00000001405BA920
void sub_00000001405BA920(Vector_1405BA920* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405BA920(pVector->pBegin, pVector->pEnd);
        Element_14059F370* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
