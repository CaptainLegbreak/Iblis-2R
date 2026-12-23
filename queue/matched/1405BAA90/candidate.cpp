struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Array_1404CA380
{
    char a[0x6b0];
};
void sub_00000001405A2960(Array_1404CA380* pObject);   // 0x00000001405A2960
struct Vector_1405BAA90
{
    Array_1404CA380* pBegin;   // 0x00
    Array_1404CA380* pEnd;   // 0x08
    Array_1404CA380* pCapacity;   // 0x10
};
inline void DestroyRange_1405BAA90(Array_1404CA380* pFirst, Array_1404CA380* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A2960(pFirst);
}

// Releases a vector of 0x6b0-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x00000001405BAA90
void sub_00000001405BAA90(Vector_1405BAA90* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405BAA90(pVector->pBegin, pVector->pEnd);
        Array_1404CA380* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
