struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Owner_14050F2E0
{
    ~Owner_14050F2E0();   // 0x000000014050F2E0
    char a[0x290];
};
struct Vector_14052E4A0
{
    Owner_14050F2E0* pBegin;   // 0x00
    Owner_14050F2E0* pEnd;   // 0x08
    Owner_14050F2E0* pCapacity;   // 0x10
};
inline void DestroyRange_14052E4A0(Owner_14050F2E0* pFirst, Owner_14050F2E0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owner_14050F2E0();
}

// Releases a vector of 0x290-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014052E4A0
void sub_000000014052E4A0(Vector_14052E4A0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052E4A0(pVector->pBegin, pVector->pEnd);
        Owner_14050F2E0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
