struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Array_14047DF50
{
    char a[0x6b0];
};
void sub_0000000140534030(Array_14047DF50* pObject);   // 0x0000000140534030
struct Vector_14054BFC0
{
    Array_14047DF50* pBegin;   // 0x00
    Array_14047DF50* pEnd;   // 0x08
    Array_14047DF50* pCapacity;   // 0x10
};
inline void DestroyRange_14054BFC0(Array_14047DF50* pFirst, Array_14047DF50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140534030(pFirst);
}

// Releases a vector of 0x6b0-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014054BFC0
void sub_000000014054BFC0(Vector_14054BFC0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054BFC0(pVector->pBegin, pVector->pEnd);
        Array_14047DF50* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
