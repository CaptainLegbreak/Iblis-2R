struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_14061F0F0
{
    char aData[0x100];
};
void sub_00000001406201D0(Element_14061F0F0* pElement);   // 0x00000001406201D0

struct Vector_14061F0F0
{
    Element_14061F0F0* pBegin;              // 0x00
    Element_14061F0F0* pEnd;                // 0x08
    Element_14061F0F0* pCapacity;           // 0x10
};

inline void DestroyRange_14061F0F0(Element_14061F0F0* pFirst, Element_14061F0F0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406201D0(pFirst);
}

// Releases a vector of 0x100-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x000000014061F0F0
void sub_000000014061F0F0(Vector_14061F0F0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14061F0F0(pVector->pBegin, pVector->pEnd);
        Element_14061F0F0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
