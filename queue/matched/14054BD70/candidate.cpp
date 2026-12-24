struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Owner_140533750
{
    char a[0x1e8];
};
void sub_0000000140533750(Owner_140533750* pElement);   // 0x0000000140533750
struct Vector_14054BD70
{
    Owner_140533750* pBegin;   // 0x00
    Owner_140533750* pEnd;   // 0x08
    Owner_140533750* pCapacity;   // 0x10
};
inline void DestroyRange_14054BD70(Owner_140533750* pFirst, Owner_140533750* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140533750(pFirst);
}

// Releases a vector of 0x1e8-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014054BD70
void sub_000000014054BD70(Vector_14054BD70* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054BD70(pVector->pBegin, pVector->pEnd);
        Owner_140533750* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
