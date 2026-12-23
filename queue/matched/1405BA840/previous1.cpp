struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Owner_1405A2080
{
    char a[0x1e8];
};
void sub_00000001405A2080(Owner_1405A2080* pElement);   // 0x00000001405A2080
struct Vector_1405BA840
{
    Owner_1405A2080* pBegin;   // 0x00
    Owner_1405A2080* pEnd;   // 0x08
    Owner_1405A2080* pCapacity;   // 0x10
};
inline void DestroyRange_1405BA840(Owner_1405A2080* pFirst, Owner_1405A2080* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A2080(pFirst);
}

// Releases a vector of 0x1e8-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x00000001405BA840
void sub_00000001405BA840(Vector_1405BA840* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405BA840(pVector->pBegin, pVector->pEnd);
        Owner_1405A2080* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
