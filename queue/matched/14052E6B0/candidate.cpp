struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct PointerArray_14050F960
{
    char a[0x98];
};
void sub_000000014050F960(PointerArray_14050F960* pElement);   // 0x000000014050F960
struct Vector_14052E6B0
{
    PointerArray_14050F960* pBegin;   // 0x00
    PointerArray_14050F960* pEnd;   // 0x08
    PointerArray_14050F960* pCapacity;   // 0x10
};
inline void DestroyRange_14052E6B0(PointerArray_14050F960* pFirst, PointerArray_14050F960* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014050F960(pFirst);
}

// Releases a vector of 0x98-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014052E6B0
void sub_000000014052E6B0(Vector_14052E6B0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052E6B0(pVector->pBegin, pVector->pEnd);
        PointerArray_14050F960* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
