struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Object_0000000140172AC0 { char _unk0x00[0x80]; };
void sub_0000000140172AC0(Object_0000000140172AC0* pThis);   // 0x0000000140172AC0

struct Vector_140174D00
{
    Object_0000000140172AC0* pBegin;              // 0x00
    Object_0000000140172AC0* pEnd;                // 0x08
    Object_0000000140172AC0* pCapacity;           // 0x10
};

inline void DestroyRange_140174D00(Object_0000000140172AC0* pFirst, Object_0000000140172AC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140172AC0(pFirst);
}

// Releases a vector of 0x80-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x0000000140174D00
void sub_0000000140174D00(Vector_140174D00* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140174D00(pVector->pBegin, pVector->pEnd);
        Object_0000000140172AC0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
