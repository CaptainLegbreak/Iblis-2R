struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Object_140533370
{
    ~Object_140533370();   // 0x0000000140533370
    char a[0x160];
};
struct Vector_14054BD00
{
    Object_140533370* pBegin;   // 0x00
    Object_140533370* pEnd;   // 0x08
    Object_140533370* pCapacity;   // 0x10
};
inline void DestroyRange_14054BD00(Object_140533370* pFirst, Object_140533370* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Object_140533370();
}

// Releases a vector of 0x160-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014054BD00
void sub_000000014054BD00(Vector_14054BD00* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054BD00(pVector->pBegin, pVector->pEnd);
        Object_140533370* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
