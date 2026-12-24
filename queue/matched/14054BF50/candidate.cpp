struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Owner_140533DF0 { char _unk0x00[0x38]; };
void sub_0000000140533DF0(Owner_140533DF0* pThis);   // 0x0000000140533DF0

struct Vector_14054BF50
{
    Owner_140533DF0* pBegin;              // 0x00
    Owner_140533DF0* pEnd;                // 0x08
    Owner_140533DF0* pCapacity;           // 0x10
};

inline void DestroyRange_14054BF50(Owner_140533DF0* pFirst, Owner_140533DF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140533DF0(pFirst);
}

// Releases a vector of 0x38-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x000000014054BF50
void sub_000000014054BF50(Vector_14054BF50* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054BF50(pVector->pBegin, pVector->pEnd);
        Owner_140533DF0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
