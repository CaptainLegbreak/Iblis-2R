struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct sub_00000001405783E0_Element
{
    char a[0x290];
};
void sub_000000014057DCF0(sub_00000001405783E0_Element* pElement);   // 0x000000014057DCF0
struct Vector_14059CDD0
{
    sub_00000001405783E0_Element* pBegin;   // 0x00
    sub_00000001405783E0_Element* pEnd;   // 0x08
    sub_00000001405783E0_Element* pCapacity;   // 0x10
};
inline void DestroyRange_14059CDD0(sub_00000001405783E0_Element* pFirst, sub_00000001405783E0_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057DCF0(pFirst);
}

// Releases a vector of 0x290-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014059CDD0
void sub_000000014059CDD0(Vector_14059CDD0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059CDD0(pVector->pBegin, pVector->pEnd);
        sub_00000001405783E0_Element* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
