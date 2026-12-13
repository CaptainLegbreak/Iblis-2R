struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_14059FFF0 { char _unk0x00[0x38]; };
void sub_00000001405A2720(Element_14059FFF0* pElement);   // 0x00000001405A2720

struct Vector_1405BAA20
{
    Element_14059FFF0* pBegin;              // 0x00
    Element_14059FFF0* pEnd;                // 0x08
    Element_14059FFF0* pCapacity;           // 0x10
};

inline void DestroyRange_1405BAA20(Element_14059FFF0* pFirst, Element_14059FFF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A2720(pFirst);
}

// Releases a vector of 0x38-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001405BAA20
void sub_00000001405BAA20(Vector_1405BAA20* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405BAA20(pVector->pBegin, pVector->pEnd);
        Element_14059FFF0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
