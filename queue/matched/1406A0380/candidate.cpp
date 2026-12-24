struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Array_0000000140077270
{
    char aData[0xB98];
};
void sub_0000000140077270(Array_0000000140077270* pArray);   // 0x0000000140077270

struct Vector_1406A0380
{
    Array_0000000140077270* pBegin;              // 0x00
    Array_0000000140077270* pEnd;                // 0x08
    Array_0000000140077270* pCapacity;           // 0x10
};

inline void DestroyRange_1406A0380(Array_0000000140077270* pFirst, Array_0000000140077270* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140077270(pFirst);
}

// Releases a vector of 0xB98-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001406A0380
void sub_00000001406A0380(Vector_1406A0380* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1406A0380(pVector->pBegin, pVector->pEnd);
        Array_0000000140077270* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
