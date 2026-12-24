struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Object_140172910
{
    char aData[0x110];
};
void sub_0000000140172910(Object_140172910* pThis);   // 0x0000000140172910

struct Vector_140174C90
{
    Object_140172910* pBegin;              // 0x00
    Object_140172910* pEnd;                // 0x08
    Object_140172910* pCapacity;           // 0x10
};

inline void DestroyRange_140174C90(Object_140172910* pFirst, Object_140172910* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140172910(pFirst);
}

// Releases a vector of 0x110-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x0000000140174C90
void sub_0000000140174C90(Vector_140174C90* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140174C90(pVector->pBegin, pVector->pEnd);
        Object_140172910* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
