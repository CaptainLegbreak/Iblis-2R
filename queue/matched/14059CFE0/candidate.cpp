struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct PointerArray_14057E370
{
    char a[0x98];
};
void sub_000000014057E370(PointerArray_14057E370* pElement);   // 0x000000014057E370
struct Vector_14059CFE0
{
    PointerArray_14057E370* pBegin;   // 0x00
    PointerArray_14057E370* pEnd;   // 0x08
    PointerArray_14057E370* pCapacity;   // 0x10
};
inline void DestroyRange_14059CFE0(PointerArray_14057E370* pFirst, PointerArray_14057E370* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057E370(pFirst);
}

// Releases a vector of 0x98-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014059CFE0
void sub_000000014059CFE0(Vector_14059CFE0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059CFE0(pVector->pBegin, pVector->pEnd);
        PointerArray_14057E370* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
