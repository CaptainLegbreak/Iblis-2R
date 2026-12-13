struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1405A0C50
{
    char a[0x418];
};
void sub_00000001405A3480(Element_1405A0C50* pElement);   // 0x00000001405A3480
struct Vector_1405BAB90
{
    Element_1405A0C50* pBegin;   // 0x00
    Element_1405A0C50* pEnd;   // 0x08
    Element_1405A0C50* pCapacity;   // 0x10
};
inline void DestroyRange_1405BAB90(Element_1405A0C50* pFirst, Element_1405A0C50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A3480(pFirst);
}

// Releases a vector of 0x418-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x00000001405BAB90
void sub_00000001405BAB90(Vector_1405BAB90* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405BAB90(pVector->pBegin, pVector->pEnd);
        Element_1405A0C50* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
