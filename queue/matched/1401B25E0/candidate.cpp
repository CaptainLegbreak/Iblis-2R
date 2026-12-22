struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Object_1401B0260
{
    char aData[0x110];
};
void sub_00000001401B0260(Object_1401B0260* pThis);   // 0x00000001401B0260

struct Vector_1401B25E0
{
    Object_1401B0260* pBegin;              // 0x00
    Object_1401B0260* pEnd;                // 0x08
    Object_1401B0260* pCapacity;           // 0x10
};

inline void DestroyRange_1401B25E0(Object_1401B0260* pFirst, Object_1401B0260* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001401B0260(pFirst);
}

// Releases a vector of 0x110-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001401B25E0
void sub_00000001401B25E0(Vector_1401B25E0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1401B25E0(pVector->pBegin, pVector->pEnd);
        Object_1401B0260* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
