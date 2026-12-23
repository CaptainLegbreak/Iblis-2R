struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Object_00000001401B0410 { char _unk0x00[0x80]; };
void sub_00000001401B0410(Object_00000001401B0410* pThis);   // 0x00000001401B0410

struct Vector_1401B2650
{
    Object_00000001401B0410* pBegin;              // 0x00
    Object_00000001401B0410* pEnd;                // 0x08
    Object_00000001401B0410* pCapacity;           // 0x10
};

inline void DestroyRange_1401B2650(Object_00000001401B0410* pFirst, Object_00000001401B0410* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001401B0410(pFirst);
}

// Releases a vector of 0x80-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001401B2650
void sub_00000001401B2650(Vector_1401B2650* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1401B2650(pVector->pBegin, pVector->pEnd);
        Object_00000001401B0410* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
